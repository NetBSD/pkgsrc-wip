$NetBSD$

Use closefrom() on BSD instead of the /proc-based descriptor loop (jdk25u).

--- src/jdk.jdwp.agent/unix/native/libjdwp/exec_md.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/jdk.jdwp.agent/unix/native/libjdwp/exec_md.c	2026-07-24 20:22:09.000000000 +0300
@@ -65,6 +65,12 @@
 static int
 closeDescriptors(void)
 {
+#if defined(__FreeBSD__)
+    closefrom(STDERR_FILENO + 1);
+#elif defined(_BSDONLY_SOURCE)
+    int err;
+    RESTARTABLE(closefrom(STDERR_FILENO + 1), err);
+#else
     DIR *dp;
     struct dirent *dirp;
     /* leave out standard input/output/error descriptors */
@@ -109,6 +115,7 @@
 
     (void)closedir(dp);
 
+#endif
     return 1; // success
 }
 
