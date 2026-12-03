$NetBSD$

FilteredGestureProvider is no longer ref-counted in this Chromium version.
Use std::make_unique instead of base::MakeRefCounted in the constructor.

--- cef/libcef/browser/osr/render_widget_host_view_osr.cc.orig
+++ cef/libcef/browser/osr/render_widget_host_view_osr.cc
@@ -216,7 +216,7 @@
       parent_host_view_(parent_host_view),
       pinch_zoom_enabled_(input::switches::IsPinchToZoomEnabled()),
       mouse_wheel_phase_handler_(this),
-      gesture_provider_(base::MakeRefCounted<ui::FilteredGestureProvider>(
+      gesture_provider_(std::make_unique<ui::FilteredGestureProvider>(
           CreateGestureProviderConfig(),
           this)),
       weak_ptr_factory_(this) {
