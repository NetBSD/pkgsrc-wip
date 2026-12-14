$NetBSD$

* Add FreeBSD and NetBSD support

--- remote/node_modules/.pnpm/node-pty@1.2.0-beta.19/node_modules/node-pty/src/unix/pty.cc.orig	2026-11-24 11:16:01.255937742 +0000
+++ remote/node_modules/.pnpm/node-pty@1.2.0-beta.19/node_modules/node-pty/src/unix/pty.cc
@@ -44,7 +44,7 @@
 #elif defined(__FreeBSD__)
 #include <libutil.h>
 #include <termios.h>
-#elif defined(__OpenBSD__)
+#elif defined(__OpenBSD__) || defined(__NetBSD__)
 #include <util.h>
 #include <termios.h>
 #endif
@@ -112,7 +112,7 @@ struct ExitEvent {
   int exit_code = 0, signal_code = 0;
 };
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(__FreeBSD__) || defined(__NetBSD__)
 
 struct linux_dirent64 {
   uint64_t d_ino;
@@ -138,6 +138,7 @@ pty_close_inherited_fds() {
  */
 static void
 pty_close_inherited_fds() {
+#if defined(__linux__)
   // Try close_range() first (Linux 5.9+, glibc 2.34+)
   #if defined(SYS_close_range) && defined(CLOSE_RANGE_CLOEXEC)
   if (syscall(SYS_close_range, 3, ~0U, CLOSE_RANGE_CLOEXEC) == 0) {
@@ -162,6 +163,13 @@ pty_close_inherited_fds() {
     if (n == 0)
       return;
   }
+#elif defined(__FreeBSD__)
+  #if defined(CLOSE_RANGE_CLOEXEC)
+  if (close_range(3, ~0U, CLOSE_RANGE_CLOEXEC) == 0) {
+    return;
+  }
+  #endif
+#endif
 
   int fd;
   // Set the CLOEXEC flag on all open descriptors. Unconditionally try the first
