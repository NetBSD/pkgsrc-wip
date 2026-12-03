$NetBSD$

Fix cef_get_xdisplay() for this Chromium version: XDisplay type is not
available without including <X11\/Xlib.h> (which conflicts with Chromium's
X11 wrapper headers). Use struct _XDisplay* and the .display() accessor
instead.

--- cef/libcef/browser/native/window_x11.cc.orig
+++ cef/libcef/browser/native/window_x11.cc
@@ -107,11 +107,11 @@
 
 }  // namespace
 
-CEF_EXPORT XDisplay* cef_get_xdisplay() {
+CEF_EXPORT struct _XDisplay* cef_get_xdisplay() {
   if (!CEF_CURRENTLY_ON(CEF_UIT)) {
     return nullptr;
   }
-  return x11::Connection::Get()->GetXlibDisplay();
+  return x11::Connection::Get()->GetXlibDisplay().display();
 }
 
 CefWindowX11::CefWindowX11(CefRefPtr<CefBrowserHostBase> browser,
