$NetBSD$

BSD <sys/types.h> does not define intptr_t; include <stdint.h> for _ALLBSD_SOURCE (jdk25u).

--- src/java.desktop/unix/native/libawt/java2d/j2d_md.h.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.desktop/unix/native/libawt/java2d/j2d_md.h	2026-07-24 20:22:09.000000000 +0300
@@ -28,11 +28,11 @@
 #include <sys/types.h>
 
 /*
- * Linux and MACOSX's version of <sys/types.h> does not define intptr_t
+ * Linux, MACOSX and BSD's version of <sys/types.h> does not define intptr_t
  */
-#if defined(__linux__) || defined(MACOSX)
+#if defined(__linux__) || defined(MACOSX) || defined(_ALLBSD_SOURCE)
 #include <stdint.h>
-#endif /* __linux__ || MACOSX */
+#endif /* __linux__ || MACOSX || _ALLBSD_SOURCE */
 
 typedef unsigned char   jubyte;
 typedef unsigned short  jushort;
