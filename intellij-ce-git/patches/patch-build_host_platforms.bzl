$NetBSD$

Add netbsd_x64 to HOST_PLATFORMS so the composer treats it like every other host platform.

--- build/host_platforms.bzl
+++ build/host_platforms.bzl
@@ -10,6 +10,7 @@
     "darwin_x64",
     "linux_aarch64",
     "linux_x64",
+    "netbsd_x64",
     "windows_aarch64",
     "windows_x64",
 ]
