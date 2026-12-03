$NetBSD$

--- third_party/crashpad/crashpad/client/simulate_crash.orig	2026-11-20 20:37:29.698160660 +0300
+++ third_party/crashpad/crashpad/client/simulate_crash.h	2026-11-20 20:37:29.704573379 +0300
@@ -26,6 +26,10 @@
 #include "client/simulate_crash_win.h"
 #elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
 #include "client/simulate_crash_linux.h"
+#elif BUILDFLAG(IS_BSD)
+#define CRASHPAD_SIMULATE_CRASH() \
+  do {                            \
+  } while (false)
 #endif
 // IWYU pragma: end_exports
 
