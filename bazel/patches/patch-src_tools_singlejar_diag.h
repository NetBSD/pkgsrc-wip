$NetBSD: patch-src_tools_singlejar_diag.h,v 1.1 2026/11/07 00:00:00 wiz Exp $

# Treat NetBSD like the other BSDs in diag.h so the singlejar tool uses err.h
# for its diagnostics on NetBSD.

--- src/tools/singlejar/diag.h.orig
+++ src/tools/singlejar/diag.h
@@ -20,7 +20,7 @@
  * for portability.
  */
 #if defined(__APPLE__) || defined(__linux__) || defined(__FreeBSD__) || \
-    defined(__OpenBSD__)
+    defined(__OpenBSD__) || defined(__NetBSD__)
 
 #include <err.h>
 #define diag_err(...) err(__VA_ARGS__)
