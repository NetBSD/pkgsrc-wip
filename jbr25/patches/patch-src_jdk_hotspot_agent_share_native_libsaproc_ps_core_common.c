$NetBSD$

Enable the CDS archive workaround and the required includes on BSD (_ALLBSD_SOURCE/_BSDONLY_SOURCE), as jdk25u does.

--- src/jdk.hotspot.agent/share/native/libsaproc/ps_core_common.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/jdk.hotspot.agent/share/native/libsaproc/ps_core_common.c	2026-07-24 20:22:09.000000000 +0300
@@ -22,7 +22,7 @@
  *
  */
 
-#if defined(LINUX) || defined(__APPLE__)
+#if defined(LINUX) || defined(__APPLE__) || defined(_ALLBSD_SOURCE)
 #include <unistd.h>
 #include <fcntl.h>
 #include <string.h>
@@ -41,6 +41,10 @@
 #include "sun_jvm_hotspot_debugger_amd64_AMD64ThreadContext.h"
 #endif
 
+#ifdef _ALLBSD_SOURCE
+#include <jni.h>
+#endif
+
 // Define a segment permission flag allowing read if there is a read flag. Otherwise use 0.
 #ifdef PF_R
 #define MAP_R_FLAG PF_R
@@ -265,15 +269,13 @@
   return true;
 }
 
-#ifdef LINUX
+#if defined(LINUX) || defined (_BSDONLY_SOURCE)
 // mangled name of CDSConfig::_static_archive_path
 #define SHARED_ARCHIVE_PATH_SYM "_ZN9CDSConfig26_input_static_archive_pathE"
 #define USE_SHARED_SPACES_SYM "UseSharedSpaces"
 #define SHARED_BASE_ADDRESS_SYM "SharedBaseAddress"
 #define LIBJVM_NAME "/libjvm.so"
-#endif
-
-#ifdef __APPLE__
+#elif defined(__APPLE__)
 // mangled name of CDSConfig::_static_archive_path
 #define SHARED_ARCHIVE_PATH_SYM "__ZN9CDSConfig26_input_static_archive_pathE"
 #define USE_SHARED_SPACES_SYM "_UseSharedSpaces"
@@ -281,6 +283,7 @@
 #define LIBJVM_NAME "/libjvm.dylib"
 #endif
 
+
 bool init_classsharing_workaround(struct ps_prochandle* ph) {
   lib_info* lib = ph->libs;
   while (lib != NULL) {
