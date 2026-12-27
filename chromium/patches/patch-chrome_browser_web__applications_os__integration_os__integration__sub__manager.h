$NetBSD$

* Part of patchset to build chromium on NetBSD
* Based on OpenBSD's chromium patches, and
  pkgsrc's qt5-qtwebengine patches

--- chrome/browser/web_applications/os_integration/os_integration_sub_manager.h.orig	2026-12-16 21:20:33.000000000 +0000
+++ chrome/browser/web_applications/os_integration/os_integration_sub_manager.h
@@ -42,7 +42,7 @@ struct SynchronizeOsOptions {
   // shortcut to the user (this happen on Mac).
   ShortcutCreationReason reason = SHORTCUT_CREATION_AUTOMATED;
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   std::string portal_token;
 #endif  // BUILDFLAG(IS_LINUX)
 };
