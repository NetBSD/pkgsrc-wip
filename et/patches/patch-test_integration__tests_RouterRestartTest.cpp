$NetBSD$

Add NetBSD support

--- test/integration_tests/RouterRestartTest.cpp.orig	2026-12-08 15:17:59.162683508 +0000
+++ test/integration_tests/RouterRestartTest.cpp
@@ -8,6 +8,8 @@
 #include <util.h>
 #elif __FreeBSD__
 #include <libutil.h>
+#elif __NetBSD__
+#include <util.h>
 #else
 #include <pty.h>
 #endif
