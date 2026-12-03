$NetBSD$

CEF NetBSD fix: add OS_BSD branch to include cef_bsd.h (BSD C++ wrapper
types: CefMainArgs, CefWindowInfo, handle typedefs).

--- cef/include/cef_base.orig
+++ cef/include/cef_base.h
@@ -48,6 +48,8 @@
 #include "include/internal/cef_mac.h"
 #elif defined(OS_LINUX)
 #include "include/internal/cef_linux.h"
+#elif defined(OS_BSD)
+#include "include/internal/cef_bsd.h"
 #endif
 
 ///
