$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- chrome/browser/headless/headless_mode_init.cc.orig	2026-12-19 17:11:03.280220288 +0000
+++ chrome/browser/headless/headless_mode_init.cc
@@ -25,6 +25,7 @@
 #include "content/public/common/content_switches.h"
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
+#include "components/headless/gpu_util/headless_gpu_util.h"  // nogncheck
 #include "ui/gl/gl_switches.h"               // nogncheck
 #include "ui/ozone/public/ozone_switches.h"  // nogncheck
 #endif
