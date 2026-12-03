$NetBSD$

ChromeMainDelegate::CleanupOnUIThread() does not exist in this Chromium
version. Remove the call to the non-existent method.

--- cef/libcef/browser/main_runner.cc.orig	2026-11-27 13:30:00.000000000 +0300
+++ cef/libcef/browser/main_runner.cc
@@ -463,5 +463,4 @@ void CefMainRunner::BeforeUIThreadShutdo
         CefAppManager::Get()->GetContentClient()->browser())
         ->CleanupOnUIThread();
   }
-  main_delegate_->CleanupOnUIThread();
 }
