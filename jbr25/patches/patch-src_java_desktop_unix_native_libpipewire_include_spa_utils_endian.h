$NetBSD$

Use <sys/endian.h> and the _BYTE_ORDER defines for _BSDONLY_SOURCE (NetBSD), as jdk25u does.

--- src/java.desktop/unix/native/libpipewire/include/spa/utils/endian.h.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.desktop/unix/native/libpipewire/include/spa/utils/endian.h	2026-07-24 20:22:09.000000000 +0300
@@ -5,11 +5,20 @@
 #ifndef SPA_ENDIAN_H
 #define SPA_ENDIAN_H
 
-#if defined(__FreeBSD__) || defined(__MidnightBSD__)
+#if defined(_BSDONLY_SOURCE)
 #include <sys/endian.h>
 #define bswap_16 bswap16
 #define bswap_32 bswap32
 #define bswap_64 bswap64
+#ifndef __BYTE_ORDER
+#define __BYTE_ORDER _BYTE_ORDER
+#endif
+#ifndef __BIG_ENDIAN
+#define __BIG_ENDIAN _BIG_ENDIAN
+#endif
+#ifndef __LITTLE_ENDIAN
+#define __LITTLE_ENDIAN _LITTLE_ENDIAN
+#endif
 #elif defined(_MSC_VER) && defined(_WIN32)
 #include <stdlib.h>
 #define __LITTLE_ENDIAN 1234
