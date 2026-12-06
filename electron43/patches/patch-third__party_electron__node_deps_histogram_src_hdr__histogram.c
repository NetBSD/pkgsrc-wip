$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- third_party/electron_node/deps/histogram/src/hdr_histogram.c.orig	2026-11-21 14:12:57.000000000 +0000
+++ third_party/electron_node/deps/histogram/src/hdr_histogram.c
@@ -40,9 +40,11 @@
      - _MSC_VER: __builtin_cpu_supports's __cpu_model isn't linked under MSVC;
        clang-cl also defines __x86_64__/__clang__ so this exclusion is load-bearing.
      - __INTEL_COMPILER: ICC classic. */
+/* NetBSD + clang: hdr_histogram.c:(.text+0x43): undefined reference to `__cpu_model' */
 #if !defined(HDR_DISABLE_AVX2) \
     && defined(__x86_64__) \
-    && (defined(__GNUC__) || defined(__clang__)) && !defined(__INTEL_COMPILER) && !defined(_MSC_VER)
+    && (defined(__GNUC__) || defined(__clang__)) && !defined(__INTEL_COMPILER) && !defined(_MSC_VER) \
+    && !defined(__NetBSD__)
 #  define HDR_HAS_AVX2_DISPATCH 1
 #  include <immintrin.h>
 #endif
