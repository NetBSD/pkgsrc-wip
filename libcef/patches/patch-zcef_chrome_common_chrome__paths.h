$NetBSD$

--- chrome/common/chrome_paths.orig	2026-11-19 22:47:57.185640634 +0300
+++ chrome/common/chrome_paths.h	2026-11-19 22:48:06.709581841 +0300
@@ -7,6 +7,7 @@
 
 #include "build/branding_buildflags.h"
 #include "build/build_config.h"
+#include "cef/libcef/features/features.h"
 #include "extensions/buildflags/buildflags.h"
 #include "third_party/widevine/cdm/buildflags.h"
 
