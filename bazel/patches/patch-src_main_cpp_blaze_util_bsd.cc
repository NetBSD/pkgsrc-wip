$NetBSD: patch-src_main_cpp_blaze_util_bsd.cc,v 1.1 2026-11-07 00:00:00 wiz Exp $

# Add a __NetBSD__ branch to the BSD launcher: no libprocstat (use the argv0-based
# GetSelfPath, shared with OpenBSD), statvfs(3) instead of statfs(3), and a default
# JDK base path supplied via -DNETBSD_JAVABASE as a fallback when JAVA_HOME is unset.

--- src/main/cpp/blaze_util_bsd.cc.orig
+++ src/main/cpp/blaze_util_bsd.cc
@@ -15,6 +15,17 @@
 #if defined(__FreeBSD__)
 # define HAVE_PROCSTAT
 # define STANDARD_JAVABASE "/usr/local/openjdk8"
+#elif defined(__NetBSD__)
+// NetBSD has no libprocstat; use the argv0-based GetSelfPath below.
+// The JDK base is supplied by the build as -DNETBSD_JAVABASE=<path>; stringize
+// it into a literal so this patch carries no hard-coded pkgsrc PREFIX.
+# define _BLAZE_STR_(x) #x
+# define _BLAZE_STR(x) _BLAZE_STR_(x)
+#if defined(NETBSD_JAVABASE)
+# define STANDARD_JAVABASE _BLAZE_STR(NETBSD_JAVABASE)
+#else
+# error NETBSD_JAVABASE must be defined on the compiler command line
+#endif
 #elif defined(__OpenBSD__)
 # define STANDARD_JAVABASE "/usr/local/jdk-17"
 #else
@@ -81,8 +92,15 @@
 }
 
 void WarnFilesystemType(const blaze_util::Path &output_base) {
+#if defined(__NetBSD__)
+  // NetBSD has no BSD-style statfs(3); use the POSIX statvfs(3) interface,
+  // whose struct also exposes f_fstypename.
+  struct statvfs buf = {};
+  if (statvfs(output_base.AsNativePath().c_str(), &buf) < 0) {
+#else
   struct statfs buf = {};
   if (statfs(output_base.AsNativePath().c_str(), &buf) < 0) {
+#endif
     BAZEL_LOG(WARNING) << "couldn't get file system type information for '"
                        << output_base.AsPrintablePath()
                        << "': " << strerror(errno);
@@ -119,7 +137,7 @@
   }
   procstat_close(procstat);
   return string(buffer);
-#elif defined(__OpenBSD__)
+#elif defined(__NetBSD__) || defined(__OpenBSD__)
   // OpenBSD does not provide a way for a running process to find a path to its
   // own executable, so we try to figure out a path by inspecting argv[0]. In
   // theory this is inadequate, since the parent process can set argv[0] to
