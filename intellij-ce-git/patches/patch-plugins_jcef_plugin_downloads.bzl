$NetBSD$

Add jcef_netbsd_repository: wrap the JCEF_NETBSD_TARBALL tarball (the wip/jcef natives the package packs) in the same :files shape download_repo produces.

--- plugins/jcef/plugin/downloads.bzl
+++ plugins/jcef/plugin/downloads.bzl
@@ -11,9 +11,48 @@
     parts = platform_parts(platform)
     return "%s/jcef-%s-%s-%s.tar.gz" % (INTELLIJ_JBR_URL, JBR_OS_SUFFIX[parts.os], parts.arch, jcef_build)
 
+# NetBSD hosts. No jcef archive is published for NetBSD, so the row takes the natives the pkgsrc package of the IDE
+# depends on: wip/jcef installs `libjcef.so` and `jcef_helper` under `${PREFIX}/lib/jcef`. The Makefile of
+# wip/intellij-ce-git packs those two files into a tarball with the `jcef/` prefix the layout transform of the plugin
+# expects, and names it through the `JCEF_NETBSD_TARBALL` environment variable; this rule wraps it in the same
+# `:files` shape `download_repo` produces. See `rs/private/netbsd_toml2json.bzl` of @rules_rs for the same pattern.
+def _jcef_netbsd_impl(repository_ctx):
+    tarball = repository_ctx.os.environ.get("JCEF_NETBSD_TARBALL")
+    if not tarball:
+        fail(
+            "JCEF_NETBSD_TARBALL must be an absolute path to a jcef tarball whose entries carry a `jcef/` prefix. " +
+            "No jcef archive is published for NetBSD; the pkgsrc package of @community depends on wip/jcef and " +
+            "packs its ${PREFIX}/lib/jcef natives into the tarball. See plugins/jcef/plugin/downloads.bzl.",
+        )
+    repository_ctx.file(
+        "BUILD.bazel",
+        """package(default_visibility = ["//visibility:public"])
+
+exports_files(["jcef.tar.gz"])
+
+filegroup(
+    name = "files",
+    srcs = ["jcef.tar.gz"],
+)
+""",
+    )
+    repository_ctx.symlink(tarball, "jcef.tar.gz")
+    repository_ctx.file("WORKSPACE", 'workspace(name = "{name}")\n'.format(name = repository_ctx.name))
+
+    # The tarball lives outside the repository and is rebuilt by the package.
+    repository_ctx.repo_metadata(reproducible = False)
+
+jcef_netbsd_repository = repository_rule(
+    implementation = _jcef_netbsd_impl,
+    environ = ["JCEF_NETBSD_TARBALL"],
+)
+
 def _jcef_downloads_impl(module_ctx):
     jcef_build = pinned(read_properties(module_ctx, _DEPENDENCIES), _DEPENDENCIES, "jcefBuild")
     for platform in HOST_PLATFORMS:
+        if platform_parts(platform).os == "netbsd":
+            # The `jcef_netbsd_x64` repository of `downloads.MODULE.bazel` serves this row.
+            continue
         download_repo(
             name = "jcef_%s" % platform,
             urls = [jcef_url(platform, jcef_build)],
