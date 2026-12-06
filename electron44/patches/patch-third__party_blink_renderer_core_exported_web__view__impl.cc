$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- third_party/blink/renderer/core/exported/web_view_impl.cc.orig	2026-12-06 15:56:23.996274493 +0000
+++ third_party/blink/renderer/core/exported/web_view_impl.cc
@@ -195,6 +195,7 @@
 #include "third_party/icu/source/common/unicode/uscript.h"
 #include "ui/base/mojom/menu_source_type.mojom-blink.h"
 #include "ui/base/ui_base_features.h"
+#include "ui/gfx/geometry/rect_f.h"
 #include "ui/gfx/geometry/skia_conversions.h"
 
 #if BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
