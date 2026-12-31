$NetBSD$

sysctlbyname() needs <sys/sysctl.h>; only the macOS block included it.

--- src/hotspot/os_cpu/bsd_x86/os_bsd_x86.cpp.orig	2026-12-15 12:21:08.443871764 +0300
+++ src/hotspot/os_cpu/bsd_x86/os_bsd_x86.cpp	2026-12-15 12:23:04.974854269 +0300
@@ -63,6 +63,7 @@
 # include <unistd.h>
 # include <sys/resource.h>
 # include <sys/stat.h>
+# include <sys/sysctl.h>
 # include <sys/time.h>
 # include <sys/utsname.h>
 # include <sys/socket.h>
