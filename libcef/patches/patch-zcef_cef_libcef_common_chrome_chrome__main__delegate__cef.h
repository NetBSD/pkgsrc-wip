$NetBSD$

CEF NetBSD fix: remove 'override' from GetResourceBundleDelegate() since
this method is not declared virtual in the base ChromeMainDelegate class
in this Chromium version. It remains a valid non-virtual member function.

--- cef/libcef/common/chrome/chrome_main_delegate_cef.orig
+++ cef/libcef/common/chrome/chrome_main_delegate_cef.h
@@ -52,7 +52,7 @@
   content::ContentClient* CreateContentClient() override;
   content::ContentBrowserClient* CreateContentBrowserClient() override;
   content::ContentRendererClient* CreateContentRendererClient() override;
-  ui::ResourceBundle::Delegate* GetResourceBundleDelegate() override {
+  ui::ResourceBundle::Delegate* GetResourceBundleDelegate() {
     return &resource_bundle_delegate_;
   }
 
