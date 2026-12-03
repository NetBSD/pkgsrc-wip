$NetBSD: patch-src_tools_singlejar_port.h,v 1.1 2026/11/07 00:00:00 wiz Exp $

# Define off64_t as int64_t on NetBSD (as on OpenBSD) for the singlejar tool's
# portable file-offset type.

--- src/tools/singlejar/port.h.orig
+++ src/tools/singlejar/port.h
@@ -32,7 +32,7 @@
 typedef off_t off64_t;
 #elif defined(_WIN32)
 typedef __int64 off64_t;
-#elif defined(__OpenBSD__)
+#elif defined(__OpenBSD__) || defined(__NetBSD__)
 typedef int64_t off64_t;
 #endif
 static_assert(sizeof(off64_t) == 8, "File offset type must be 64-bit");
