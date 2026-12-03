$NetBSD: patch-src_tools_singlejar_zip_headers.h,v 1.1 2026/11/07 00:00:00 wiz Exp $

# Include <sys/endian.h> on NetBSD (as on FreeBSD/OpenBSD) for the singlejar zip
# endianness helpers, rather than the Linux <endian.h>.

--- src/tools/singlejar/zip_headers.h.orig
+++ src/tools/singlejar/zip_headers.h
@@ -27,7 +27,7 @@
 
 #if defined(__linux__)
 #include <endian.h>
-#elif defined(__FreeBSD__) || defined(__OpenBSD__)
+#elif defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
 #include <sys/endian.h>
 #elif defined(__APPLE__) || defined(_WIN32)
 // Hopefully OSX and Windows will keep running solely on little endian CPUs, so:
