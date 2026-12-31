$NetBSD$

BSD has no glibc-style memalign(); use posix_memalign() for _ALLBSD_SOURCE and skip <malloc.h> there (jdk25u).

--- src/java.desktop/share/native/common/awt/medialib/mlib_sys.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.desktop/share/native/common/awt/medialib/mlib_sys.c	2026-07-24 20:22:09.000000000 +0300
@@ -29,7 +29,7 @@
 #ifdef MACOSX
 #include <unistd.h>
 #include <sys/param.h>
-#else
+#elif !defined(_BSDONLY_SOURCE)
 #include <malloc.h>
 #endif
 #include <mlib_types.h>
@@ -81,6 +81,9 @@
   return (void *) malloc(size);
 #elif defined(MACOSX)
   return valloc(size);
+#elif defined(_ALLBSD_SOURCE)
+  void *ret;
+  return posix_memalign(&ret, 8, size) ? NULL : ret;
 #else
   return (void *) memalign(8, size);
 #endif /* _MSC_VER */
