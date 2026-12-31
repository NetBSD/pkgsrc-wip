$NetBSD$

Add the netbsd_x64 home plan: bundle the package fsnotifier, bundle no restarter, and use idea64.vmoptions as the vmoptions file.

--- build/dev_dist_plan.bzl
+++ build/dev_dist_plan.bzl
@@ -37,6 +37,11 @@
         struct(source = "@restarter_extracted//:Linux-X86_64/restarter", path = "bin/restarter", executable = True),
         struct(source = "//bin:linux/amd64/fsnotifier", path = "bin/fsnotifier", executable = True),
     ],
+    # NetBSD takes the fsnotifier of the sysutils/intellij-fsnotifier package and bundles no restarter: the pkgsrc
+    # package copies both into the checkout before the build (see the Makefile of wip/intellij-ce-git).
+    "netbsd_x64": [
+        struct(source = "//bin:netbsd/amd64/fsnotifier", path = "bin/fsnotifier", executable = True),
+    ],
     "windows_aarch64": [
         struct(source = "@restarter_extracted//:Windows-AArch64/restarter.exe", path = "bin/restarter.exe", executable = True),
         struct(source = "//bin:win/aarch64/WinProcessListHelper.exe", path = "bin/WinProcessListHelper.exe", executable = False),
@@ -68,6 +73,7 @@
     vmoptions = {
         "darwin": "idea.vmoptions",
         "linux": "idea64.vmoptions",
+        "netbsd": "idea64.vmoptions",
         "windows": "idea64.exe.vmoptions",
     },
     mac_bundle = struct(icons = {
