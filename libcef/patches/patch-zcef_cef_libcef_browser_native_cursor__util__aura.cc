$NetBSD$

Add BSD platform support by extending the IS_LINUX include guard to also
cover IS_BSD, so that ui::X11Cursor is available for cursor handling.
Also fix xcursor() cast: x11::Cursor is an enum class (uint32_t) returned by
value, so cast through uintptr_t to get the XCursor resource ID as void*.

--- cef/libcef/browser/native/cursor_util_aura.cc.orig
+++ cef/libcef/browser/native/cursor_util_aura.cc
@@ -14,7 +14,7 @@
 #include "ui/display/screen.h"
 #include "ui/wm/core/cursor_loader.h"
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "ui/base/ozone_buildflags.h"
 #if BUILDFLAG(SUPPORTS_OZONE_X11)
 #include "ui/base/x/x11_cursor.h"
@@ -111,7 +111,7 @@
 // See https://crbug.com/1029142 for background.
 using CursorType = ui::X11Cursor;
 inline cef_cursor_handle_t GetCursorHandleImpl(CursorType* cursor) {
-  return static_cast<cef_cursor_handle_t>(cursor->xcursor());
+  return reinterpret_cast<cef_cursor_handle_t>(static_cast<uintptr_t>(cursor->xcursor()));
 }
 #elif BUILDFLAG(IS_OZONE)
 using CursorType = ui::BitmapCursor;
