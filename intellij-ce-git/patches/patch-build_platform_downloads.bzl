$NetBSD$

Replace the two JBR downloads of the netbsd platform with empty local repositories: the package bundles no runtime, the build and the installed IDE run the system JBR.

--- build/platform_downloads.bzl
+++ build/platform_downloads.bzl
@@ -9,6 +9,25 @@
 
 _DEPENDENCIES = Label("//build:dependencies/dependencies.properties")
 
+# NetBSD bundles no runtime of its own: the build and the installed IDE both run the system JBR the pkgsrc package
+# depends on (wip/jbr25, see JBR_NETBSD_HOME in `jbr-toolchains.bzl`). The two repositories a netbsd host row names
+# exist so the platform set and the composer can treat it like every other platform; they carry no files.
+_NETBSD_LOCAL_BUILD = """package(default_visibility = ["//visibility:public"])
+
+filegroup(
+    name = "files",
+    srcs = [],
+)
+"""
+
+def _netbsd_local_repo_impl(repository_ctx):
+    repository_ctx.file("BUILD.bazel", _NETBSD_LOCAL_BUILD, executable = False)
+    return repository_ctx.repo_metadata(reproducible = True)
+
+_netbsd_local_repo = repository_rule(
+    implementation = _netbsd_local_repo_impl,
+)
+
 def _runtime_build_parts(runtime_build):
     major_version, separator, build_number = runtime_build.partition("b")
     if not separator or not major_version or not build_number:
@@ -73,6 +92,13 @@
 
     runtime_build = pinned(dependencies, _DEPENDENCIES, "runtimeBuild")
     for platform in HOST_PLATFORMS:
+        if platform_parts(platform).os == "netbsd":
+            # No JBR archive is published for NetBSD, and the package bundles no runtime: the empty repositories
+            # below stand in for the two downloads of every other platform.
+            _netbsd_local_repo(name = "jbr_%s" % platform)
+            _netbsd_local_repo(name = "jbr_runtime_%s_extracted" % platform)
+            continue
+
         # The JBR that IDE Starter launches an IDE under test on
         download_repo(
             name = "jbr_%s" % platform,
