$NetBSD$

Fix cef_get_xdisplay() for this Chromium version: XDisplay type is not
available without including <X11/Xlib.h> (which conflicts with Chromium's
X11 wrapper headers). Use struct _XDisplay* and the .display() accessor
instead. Also add extern "C" so the symbol is exported with C linkage
(cef_get_xdisplay) instead of C++ mangled (_Z16cef_get_xdisplayv), which
is required by the version script (global: cef_*;) and by JCEF's
temp_window_x11.cc.

--- cef/libcef/browser/native/window_x11.cc
+++ cef/libcef/browser/native/window_x11.cc
@@ -107,11 +107,11 @@
 
 }  // namespace
 
-CEF_EXPORT XDisplay* cef_get_xdisplay() {
+extern "C" CEF_EXPORT struct _XDisplay* cef_get_xdisplay() {
   if (!CEF_CURRENTLY_ON(CEF_UIT)) {
     return nullptr;
   }
-  return x11::Connection::Get()->GetXlibDisplay();
+  return x11::Connection::Get()->GetXlibDisplay().display();
 }
 
 CefWindowX11::CefWindowX11(CefRefPtr<CefBrowserHostBase> browser,
