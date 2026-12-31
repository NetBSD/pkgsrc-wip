$NetBSD$

BSD platform defines for *BSD builds, matching the battleblow jdk25u fork
used by lang/openjdk25:

- CFLAGS_OS_DEF_JVM: JBR gates platform headers (signal.h/ucontext.h) and
  g_isnan in globalDefinitions_gcc.hpp, and its own hotspot BSD code paths
  (os_posix.cpp, arguments.cpp, os.cpp, ...) on _ALLBSD_SOURCE; hotspot
  needs the define too.
- _BSDONLY_SOURCE (non-Apple BSD): vendored jdk25u SA sources
  (jdk.hotspot.agent bsd/native/libsaproc) gate sections on it; without it
  ps_core_common.c skips needed code.
- _REENTRANT for JDK builds, as in jdk25u.

--- make/autoconf/flags-cflags.m4.orig
+++ make/autoconf/flags-cflags.m4
@@ -459,7 +459,8 @@
     CFLAGS_OS_DEF_JVM="-DAIX -D_LARGE_FILES"
     CFLAGS_OS_DEF_JDK="-D_LARGE_FILES"
   elif test "x$OPENJDK_TARGET_OS" = xbsd; then
-    CFLAGS_OS_DEF_JDK="-D_ALLBSD_SOURCE"
+    CFLAGS_OS_DEF_JVM="-D_ALLBSD_SOURCE -D_BSDONLY_SOURCE"
+    CFLAGS_OS_DEF_JDK="-D_ALLBSD_SOURCE -D_BSDONLY_SOURCE -D_REENTRANT"
   elif test "x$OPENJDK_TARGET_OS" = xwindows; then
     CFLAGS_OS_DEF_JVM="-D_WINDOWS -DWIN32 -D_JNI_IMPLEMENTATION_"
   fi
