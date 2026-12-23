$NetBSD$

NetBSD doesn't have pty.h

--- extensions/terminal/terminal.c.orig	2026-12-20 02:42:24.945796676 +0000
+++ extensions/terminal/terminal.c
@@ -9,7 +9,7 @@
 #include <vterm.h>
 #include <signal.h>
 
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__NetBSD__)
   #include <util.h>
   #include <sys/ioctl.h>
 #else
