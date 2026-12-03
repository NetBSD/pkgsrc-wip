$NetBSD: patch-third__party_blink_renderer_platform_heap_thread__local.h,v 1.1 2026/11/18 00:00:00 root Exp $

Use "local-dynamic" TLS model when building Blink heap into a shared
library (libcef.so). The default "local-exec" model produces
R_X86_64_TPOFF32 relocations that cannot be used in shared objects with
hidden symbols, causing linker errors:

  relocation R_X86_64_TPOFF32 against hidden symbol
  '_ZN5blink18g_thread_specific_E' can not be used when making a shared object

The GN arg blink_heap_inside_shared_library=true (set in the Makefile)
generates BUILDFLAG_INTERNAL_BLINK_HEAP_INSIDE_SHARED_LIBRARY() (1) in
heap_buildflags.h, which makes this header use "local-dynamic". The
BUILDING_CEF_SHARED define is a fallback for builds where the GN arg is
not set.

--- third_party/blink/renderer/platform/heap/thread_local.h.orig	2026-11-16 10:28:00.000000000 +0000
+++ third_party/blink/renderer/platform/heap/thread_local.h
@@ -30,7 +30,7 @@

 // The call is still cheaper than multiple calls through WTF/base/pthread*
 // layers.
-#if BUILDFLAG(BLINK_HEAP_INSIDE_SHARED_LIBRARY)
+#if BUILDFLAG(BLINK_HEAP_INSIDE_SHARED_LIBRARY) || defined(BUILDING_CEF_SHARED)
 #define BLINK_HEAP_HIDE_THREAD_LOCAL_IN_LIBRARY 1
 #else
 #define BLINK_HEAP_HIDE_THREAD_LOCAL_IN_LIBRARY 0
