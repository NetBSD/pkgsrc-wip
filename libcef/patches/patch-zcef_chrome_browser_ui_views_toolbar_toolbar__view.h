$NetBSD$

--- chrome/browser/ui/views/toolbar/toolbar_view.orig	2026-11-21 18:29:41.741670358 +0300
+++ chrome/browser/ui/views/toolbar/toolbar_view.h	2026-11-21 18:29:41.748272561 +0300
@@ -113,7 +113,8 @@
 
   DECLARE_CLASS_ELEMENT_IDENTIFIER_VALUE(kToolbarElementId);
 
-  ToolbarView(Browser* browser, BrowserView* browser_view);
+  ToolbarView(Browser* browser, BrowserView* browser_view,
+      std::optional<DisplayMode> display_mode);
   ToolbarView(const ToolbarView&) = delete;
   ToolbarView& operator=(const ToolbarView&) = delete;
   ~ToolbarView() override;
