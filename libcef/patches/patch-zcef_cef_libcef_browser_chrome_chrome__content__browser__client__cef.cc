$NetBSD$

ChromeContentBrowserClient::CleanupOnUIThread() does not exist in this
Chromium version. Remove the call to the non-existent base method.

--- cef/libcef/browser/chrome/chrome_content_browser_client_cef.cc.orig	2026-11-27 13:30:00.000000000 +0300
+++ cef/libcef/browser/chrome/chrome_content_browser_client_cef.cc
@@ -185,7 +185,6 @@ ChromeContentBrowserClientCef::~ChromeCo
 
 void ChromeContentBrowserClientCef::CleanupOnUIThread() {
   browser_main_parts_ = nullptr;
-  ChromeContentBrowserClient::CleanupOnUIThread();
 }
 
 std::unique_ptr<content::BrowserMainParts>
