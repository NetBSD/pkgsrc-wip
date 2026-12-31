$NetBSD$

Include <stdint.h> for _BSDONLY_SOURCE (jdk25u).

--- src/jdk.hotspot.agent/share/native/libsaproc/sadis.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/jdk.hotspot.agent/share/native/libsaproc/sadis.c	2026-07-24 20:22:09.000000000 +0300
@@ -49,6 +49,10 @@
 #include <link.h>
 #endif
 
+#ifdef _BSDONLY_SOURCE
+#include <stdint.h>
+#endif
+
 #endif
 
 #include <limits.h>
