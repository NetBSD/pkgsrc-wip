$NetBSD$

Add NetBSD support

--- test/integration_tests/EtctlOsc133Test.cpp.orig	2026-12-08 15:14:40.394524147 +0000
+++ test/integration_tests/EtctlOsc133Test.cpp
@@ -44,6 +44,8 @@ TEST_CASE("EtctlRunBracketMark (fish)", 
 #include <util.h>
 #elif __FreeBSD__
 #include <libutil.h>
+#elif __NetBSD__
+#include <util.h>
 #else
 #include <pty.h>
 #endif
