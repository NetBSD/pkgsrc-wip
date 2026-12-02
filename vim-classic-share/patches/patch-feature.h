$NetBSD$

Patch feature.h to allow pkgsrc to retarget system config to the install tree

--- feature.h.orig	2026-11-20 09:12:12.000000000 +0000
+++ feature.h
@@ -819,7 +819,7 @@
 /*
  * SYS_VIMRC_FILE	Name of the system-wide .vimrc file.
  */
-// #define SYS_VIMRC_FILE	"/etc/vimrc"
+#define SYS_VIMRC_FILE "@PKG_SYSCONFDIR@/vimrc"
 
 /*
  * SYS_GVIMRC_FILE	Name of the system-wide .gvimrc file.
