$NetBSD$

FilteredGestureProvider is no longer ref-counted in this Chromium version.
Change the member from scoped_refptr to std::unique_ptr.

--- cef/libcef/browser/osr/render_widget_host_view_osr.h.orig	2026-11-27 14:35:00.000000000 +0300
+++ cef/libcef/browser/osr/render_widget_host_view_osr.h
@@ -461,7 +461,7 @@ class CefRenderWidgetHostViewOSR : public
   uint32_t latest_capture_sequence_number_ = 0u;

   // ui::GestureProviderClient implementation.
-  scoped_refptr<ui::FilteredGestureProvider> gesture_provider_;
+  std::unique_ptr<ui::FilteredGestureProvider> gesture_provider_;

   CefMotionEventOSR pointer_state_;
   bool forward_touch_to_popup_ = false;
