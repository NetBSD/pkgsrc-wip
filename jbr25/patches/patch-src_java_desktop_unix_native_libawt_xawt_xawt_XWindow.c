$NetBSD$

Skip the Linux-only keysym workaround on BSD (keypad keys do not echo with NumLock on), as jdk25u does.

--- src/java.desktop/unix/native/libawt_xawt/xawt/XWindow.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.desktop/unix/native/libawt_xawt/xawt/XWindow.c	2026-07-24 20:22:09.000000000 +0300
@@ -905,7 +905,7 @@
 {
     KeySym originalKeysym = *keysym;
 
-#if !defined(__linux__)
+#if !defined(__linux__) && !defined(_ALLBSD_SOURCE)
     /* The following code on Linux will cause the keypad keys
      * not to echo on JTextField when the NumLock is on. The
      * keysyms will be 0, because the last parameter 2 is not defined.
