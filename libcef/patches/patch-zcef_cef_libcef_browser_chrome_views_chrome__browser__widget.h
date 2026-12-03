$NetBSD$

CEF NetBSD fix: remove 'override' from UserChangedTheme() since it is not
declared virtual in BrowserWidget in this Chromium version.

--- cef/libcef/browser/chrome/views/chrome_browser_widget.orig
+++ cef/libcef/browser/chrome/views/chrome_browser_widget.h
@@ -138,7 +138,7 @@
   bool ToggleFullscreenMode() override;
 
   // BrowserWidget methods:
-  void UserChangedTheme(BrowserThemeChangeType theme_change_type) override;
+  void UserChangedTheme(BrowserThemeChangeType theme_change_type);
 
   // views::Widget methods:
   views::internal::RootView* CreateRootView() override;
