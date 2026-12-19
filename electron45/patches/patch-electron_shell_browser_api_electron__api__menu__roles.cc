$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/shell/browser/api/electron_api_menu_roles.cc.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/shell/browser/api/electron_api_menu_roles.cc
@@ -43,7 +43,7 @@ constexpr bool kIsWin = true;
 #else
 constexpr bool kIsWin = false;
 #endif
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 constexpr bool kIsLinux = true;
 #else
 constexpr bool kIsLinux = false;
