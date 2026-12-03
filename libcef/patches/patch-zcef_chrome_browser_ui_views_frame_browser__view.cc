$NetBSD$

--- chrome/browser/ui/views/frame/browser_view.orig	2026-11-22 09:43:45.282848668 +0300
+++ chrome/browser/ui/views/frame/browser_view.cc	2026-11-22 20:14:28.706532742 +0300
@@ -922,7 +922,7 @@
       multi_contents_view_, lens_overlay_view_, context_highlight_view_));
 
   toolbar_ = top_container_->AddChildView(
-      std::make_unique<ToolbarView>(browser_.get(), this));
+      std::make_unique<ToolbarView>(browser_.get(), this, std::nullopt));
 
   top_container_separator_ = top_container_->AddChildView(
       ContentsSeparator::CreateContentsSeparator());
