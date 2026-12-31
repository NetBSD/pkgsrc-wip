$NetBSD$

NetBSD declarations: bundle no JBR runtime repository (empty filegroups stand in for the archives), take the cargo-built launcher from //bin instead of the launcher archive, and match no runtime executable patterns.

--- build/intellij_dev_dist_declarations.bzl
+++ build/intellij_dev_dist_declarations.bzl
@@ -231,11 +231,13 @@
     return Label("@jbr_runtime_%s_extracted//:files" % platform)
 
 def jbr_runtime_executable_list_label(platform):
-    """The executable list of the repository of [jbr_runtime_repository_label], or `None` for a Windows platform.
+    """The executable list of the repository of [jbr_runtime_repository_label], or `None` where there is no list.
 
     A Windows target gives a file no executable bit, so the collector does not read the list of a Windows runtime.
+    A NetBSD target bundles no runtime at all (the system JBR of the pkgsrc package serves the IDE), so its repository
+    carries no files and no list either.
     """
-    if platform_parts(platform).os == "windows":
+    if platform_parts(platform).os in ("windows", "netbsd"):
         return None
     return Label("@jbr_runtime_%s_extracted//:%s" % (platform, EXECUTABLE_LIST_NAME))
 
@@ -261,10 +263,16 @@
     the launcher, and this component places the archive bytes as they are.
     """
     parts = platform_parts(platform)
-    directory = _LAUNCHER_REPOSITORY + _LAUNCHER_ARCHIVE_OS[parts.os] + "-" + _LAUNCHER_ARCHIVE_ARCH[parts.arch] + "/"
+    directory = None
+    if parts.os != "netbsd":
+        directory = _LAUNCHER_REPOSITORY + _LAUNCHER_ARCHIVE_OS[parts.os] + "-" + _LAUNCHER_ARCHIVE_ARCH[parts.arch] + "/"
     base = launcher.base_file_name
     launchers = []
-    if parts.os == "windows":
+    if parts.os == "netbsd":
+        # The launcher archive carries no NetBSD binary. The pkgsrc package builds the same launcher from
+        # `native/XPlatLauncher` with cargo and copies it into the checkout (see the Makefile of wip/intellij-ce-git).
+        launchers.append(("//bin:netbsd/amd64/launcher", "bin/" + base))
+    elif parts.os == "windows":
         if launcher.windows_gui:
             launchers.append((directory + "xplat-launcher.exe", "bin/%s.exe" % (base if launcher.language_server else base + "64")))
         if launcher.windows_console:
@@ -293,6 +301,11 @@
     if os == "windows":
         return []
 
+    # NetBSD bundles no runtime (see jbr_runtime_executable_list_label): the repository is empty, so no pattern
+    # may name a file of it.
+    if os == "netbsd":
+        return []
+
     # BundledRuntimeImpl.executableFilesPatterns
     if os == "darwin":
         # Production omits `jspawnhelper` on macOS. The archive gives it the executable bit, and `posix_spawn` needs it.
@@ -342,7 +355,8 @@
         windows = "bin/%s.exe" % (base if launcher.language_server else base + "64")
     else:
         fail("The launcher '%s' has no Windows launcher" % base)
-    return {"darwin": "bin/" + base, "linux": "bin/" + base, "windows": windows}
+    # A NetBSD home starts through `bin/<base>` like a Linux one; `_launcher_files` places the cargo-built launcher there.
+    return {"darwin": "bin/" + base, "linux": "bin/" + base, "netbsd": "bin/" + base, "windows": windows}
 
 def _env_var_base_name(launch, program_args):
     """The base of the variables that the native launcher reads for a row with `program_args`.
