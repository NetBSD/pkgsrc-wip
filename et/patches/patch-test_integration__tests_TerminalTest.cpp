$NetBSD$

Add NetBSD support

--- test/integration_tests/TerminalTest.cpp.orig	2026-12-08 15:19:41.643766997 +0000
+++ test/integration_tests/TerminalTest.cpp
@@ -7,6 +7,8 @@
 #include <util.h>
 #elif __FreeBSD__
 #include <libutil.h>
+#elif __NetBSD__
+#include <util.h>
 #else
 #include <pty.h>
 #endif
