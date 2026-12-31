$NetBSD$

When this is defined, the NetBSD headers hide fchmod.

--- shell/net.c.orig	2026-12-29 22:18:19.000000000 +0000
+++ shell/net.c
@@ -9,7 +9,9 @@
  *
  * SPDX-License-Identifier: BSD-2-Clause
  */
+#ifdef __linux__
 #define _POSIX_C_SOURCE 200809L
+#endif
 #include <ctype.h>
 #include <errno.h>
 #include <fcntl.h>
