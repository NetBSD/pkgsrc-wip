$NetBSD$

CleanupOnUIThread() does not exist in the base ChromeContentBrowserClient
in this Chromium version, so it cannot be marked override.

--- cef/libcef/browser/chrome/chrome_content_browser_client_cef.h.orig	2026-11-27 13:30:00.000000000 +0300
+++ cef/libcef/browser/chrome/chrome_content_browser_client_cef.h
@@ -27,7 +27,7 @@ class ChromeContentBrowserClientCef : pu
 
   ~ChromeContentBrowserClientCef() override;
 
-  void CleanupOnUIThread() override;
+  void CleanupOnUIThread();
 
   // ChromeContentBrowserClient overrides.
   std::unique_ptr<content::BrowserMainParts> CreateBrowserMainParts(
