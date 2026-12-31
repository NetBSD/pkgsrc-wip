$NetBSD$

Define the netbsd java toolchain as the non-hermetic system JBR (wip/jbr25) named by JBR_NETBSD_HOME, plus a copy of the toolchain-config repository rule that remote_java_repository does not export.

--- build/jbr-toolchains.bzl
+++ build/jbr-toolchains.bzl
@@ -3,6 +3,121 @@
 JBR_VERSION = "25.0.2"
 JBR_BUILD_VERSION = "b432.48"
 
+# NetBSD has no published JBR archive, so the netbsd runtime toolchain is the system JBR the package depends on
+# (wip/jbr25, installed at ${PREFIX}/java/jbr25). `java_runtime` with an absolute `java_home` and no `srcs` or `java`
+# denotes a non-hermetic runtime at a well-known path, so nothing is downloaded or copied. The pkgsrc Makefile passes
+# the path as JBR_NETBSD_HOME; the default below is the pkgsrc install location, spelled as the @PREFIX@
+# placeholder that the package Makefile substitutes right after patching (see SUBST_CLASSES there).
+_NETBSD_JBR_HOME_DEFAULT = "@PREFIX@/java/jbr25"
+
+_NETBSD_JDK_BUILD = """load("@rules_java//java/toolchains:java_runtime.bzl", "java_runtime")
+
+package(default_visibility = ["//visibility:public"])
+
+java_runtime(
+    name = "jdk",
+    java_home = "{jbr_home}",
+    version = 25,
+)
+
+filegroup(
+    name = "jdk-jmods",
+    srcs = [],
+)
+
+filegroup(
+    name = "jdk-with-jmods",
+    srcs = [":jdk"],
+)
+"""
+
+def _local_jbr25_netbsd_impl(repository_ctx):
+    jbr_home = repository_ctx.os.environ.get("JBR_NETBSD_HOME", _NETBSD_JBR_HOME_DEFAULT)
+    check = repository_ctx.execute(["test", "-x", jbr_home + "/bin/java"])
+    if check.return_code != 0:
+        fail("JBR_NETBSD_HOME='%s' has no executable bin/java; install the jbr25 package or set JBR_NETBSD_HOME" % jbr_home)
+    repository_ctx.file("BUILD.bazel", _NETBSD_JDK_BUILD.format(jbr_home = jbr_home), executable = False)
+
+    # The runtime lives outside the repository at an absolute path the jbr25 package owns, so a repo contents cache
+    # entry of one machine must not be handed to another.
+    return repository_ctx.repo_metadata(reproducible = False)
+
+_local_jbr25_netbsd = repository_rule(
+    implementation = _local_jbr25_netbsd_impl,
+    environ = ["JBR_NETBSD_HOME"],
+)
+
+# A copy of the private toolchain-config repository rule of `remote_java_repository`, which does not export it.
+def _toolchain_config_impl(ctx):
+    ctx.file("WORKSPACE", "workspace(name = \"{name}\")\n".format(name = ctx.name))
+    ctx.file("BUILD.bazel", ctx.attr.build_file)
+
+_toolchain_config = repository_rule(
+    local = True,
+    implementation = _toolchain_config_impl,
+    attrs = {
+        "build_file": attr.string(),
+    },
+)
+
+def _local_jbr25_netbsd_repos():
+    _local_jbr25_netbsd(name = "remotejbr25_netbsd")
+    _toolchain_config(
+        name = "remotejbr25_netbsd_toolchain_config_repo",
+        build_file = """
+config_setting(
+    name = "prefix_version_setting",
+    values = {"java_runtime_version": "remotejbr_25"},
+    visibility = ["//visibility:private"],
+)
+config_setting(
+    name = "version_setting",
+    values = {"java_runtime_version": "25"},
+    visibility = ["//visibility:private"],
+)
+# rules_java's toolchain_jdk_* bootstrap toolchains transition java_runtime_version to "remotejdk_25"
+# (see rules_java+/toolchains/BUILD). On NetBSD there is no remotejdk25_* toolchain, so the local JBR
+# toolchain must also answer to that flag value, otherwise runtime_toolchain_type resolution fails.
+config_setting(
+    name = "remotejdk_version_setting",
+    values = {"java_runtime_version": "remotejdk_25"},
+    visibility = ["//visibility:private"],
+)
+alias(
+    name = "version_or_prefix_version_setting",
+    actual = select({
+        ":version_setting": ":version_setting",
+        ":remotejdk_version_setting": ":remotejdk_version_setting",
+        "//conditions:default": ":prefix_version_setting",
+    }),
+    visibility = ["//visibility:private"],
+)
+toolchain(
+    name = "toolchain",
+    target_compatible_with = [
+        "@platforms//os:netbsd",
+        "@platforms//cpu:x86_64",
+    ],
+    target_settings = [":version_or_prefix_version_setting"],
+    toolchain_type = "@bazel_tools//tools/jdk:runtime_toolchain_type",
+    toolchain = "@remotejbr25_netbsd//:jdk",
+)
+toolchain(
+    name = "bootstrap_runtime_toolchain",
+    # These constraints are not required for correctness, but prevent selection of a toolchain for a
+    # different architecture. As every Java compilation toolchain depends on a bootstrap runtime in
+    # the same configuration, this constraint will not result in toolchain resolution failures.
+    exec_compatible_with = [
+        "@platforms//os:netbsd",
+        "@platforms//cpu:x86_64",
+    ],
+    target_settings = [":version_or_prefix_version_setting"],
+    toolchain_type = "@bazel_tools//tools/jdk:bootstrap_runtime_toolchain_type",
+    toolchain = "@remotejbr25_netbsd//:jdk",
+)
+""",
+    )
+
 def _remote_jbr25_repos():
     remote_java_repository(
         name = "remotejbr25_linux",
@@ -79,5 +194,6 @@
 
 def _jbr_toolchains_impl(ctx):
     _remote_jbr25_repos()
+    _local_jbr25_netbsd_repos()
 
 jbr_toolchains = module_extension(_jbr_toolchains_impl)
