$NetBSD$

CEF NetBSD fix: include cef_build.h so that OS_BSD/OS_LINUX macros are
defined before the platform-specific type includes, and add a separate
OS_BSD branch that includes cef_types_bsd.h (BSD-specific types without
Linux dmabuf dependencies).

--- cef/include/internal/cef_types.orig
+++ cef/include/internal/cef_types.h
@@ -39,6 +39,7 @@
 #include "include/internal/cef_string.h"
 #include "include/internal/cef_string_list.h"
 #include "include/internal/cef_time.h"
+#include "include/base/cef_build.h"
 #include "include/internal/cef_types_content_settings.h"
 #include "include/internal/cef_types_geometry.h"
 
@@ -49,6 +50,8 @@
 #include "include/internal/cef_types_mac.h"
 #elif defined(OS_LINUX)
 #include "include/internal/cef_types_linux.h"
+#elif defined(OS_BSD)
+#include "include/internal/cef_types_bsd.h"
 #endif
 
 // 32-bit ARGB color value, not premultiplied. The color components are always
