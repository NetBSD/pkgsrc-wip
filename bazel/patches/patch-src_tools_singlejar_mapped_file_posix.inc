$NetBSD: patch-src_tools_singlejar_mapped_file_posix.inc,v 1.1 2026/11/07 00:00:00 wiz Exp $

# Include __NetBSD__ in the 64-bit Unix guard so the singlejar mmap code compiles
# on 64-bit NetBSD (it would otherwise hit #error).

--- src/tools/singlejar/mapped_file_posix.inc.orig
+++ src/tools/singlejar/mapped_file_posix.inc
@@ -26,7 +26,7 @@
 
 // The implementation is specific to 64-bit Linux / OS X / BSD.
 #if !((defined(__linux__) || defined(__APPLE__) || defined(__FreeBSD__) || \
-       defined(__OpenBSD__)) &&                                            \
+       defined(__OpenBSD__) || defined(__NetBSD__)) &&                                            \
       __SIZEOF_POINTER__ == 8)
 #error This code for 64 bit Unix.
 #endif
