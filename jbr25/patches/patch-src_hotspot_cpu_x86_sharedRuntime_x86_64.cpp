$NetBSD$

NetBSD (like all *BSD) has no alloca.h; alloca() is declared in
stdlib.h.  Skip the include on _ALLBSD_SOURCE builds -- the same
idiom JBR already uses in src/java.base/unix/native/libjava/path_util.c.

--- src/hotspot/cpu/x86/sharedRuntime_x86_64.cpp.orig
+++ src/hotspot/cpu/x86/sharedRuntime_x86_64.cpp
@@ -22,7 +22,7 @@
  *
  */
 
-#ifndef _WINDOWS
+#if !defined(_WINDOWS) && !defined(_ALLBSD_SOURCE)
 #include "alloca.h"
 #endif
 #include "asm/macroAssembler.hpp"
