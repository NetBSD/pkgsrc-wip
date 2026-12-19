$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/shell/browser/app_package.cc.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/shell/browser/app_package.cc
@@ -23,7 +23,7 @@
 #include "third_party/icu/source/common/unicode/normalizer2.h"
 #include "third_party/icu/source/common/unicode/uchar.h"
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "base/environment.h"
 #endif
 
@@ -72,7 +72,7 @@ void Apply(const base::DictValue& manife
   } else if (const std::string* name = manifest.FindString("name")) {
     browser->SetName(Trimmed(*name));
   }
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   const std::string* desktop_name = manifest.FindString("desktopName");
   base::Environment::Create()->SetVar(
       "CHROME_DESKTOP",
