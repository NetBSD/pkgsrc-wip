$NetBSD: patch-src_main_native_unix_jni.h,v 1.1 2026/11/07 00:00:00 wiz Exp $

# Add __NetBSD__ to the portable_stat typedef guard so that NetBSD uses ::stat
# like the other BSDs rather than falling into the 64-bit struct branch.

--- src/main/native/unix_jni.h.orig
+++ src/main/native/unix_jni.h
@@ -26,7 +26,7 @@
 
 namespace blaze_jni {
 
-#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__)
+#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__)
 // stat64 is deprecated on OS X/BSD.
 typedef struct stat portable_stat_struct;
 #define portable_stat ::stat
