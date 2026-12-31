$NetBSD$

Also include <string.h> on BSD (_BSDONLY_SOURCE), as jdk25u does.

--- src/java.desktop/unix/native/common/awt/fontpath.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.desktop/unix/native/common/awt/fontpath.c	2026-07-24 20:22:09.000000000 +0300
@@ -23,7 +23,7 @@
  * questions.
  */
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(_BSDONLY_SOURCE)
 #include <string.h>
 #endif /* __linux__ */
 #include <stdio.h>
