$NetBSD$

CEF NetBSD fix: add OS_BSD to the API hash platform selection so that
CEF_API_HASH_* macros are defined on BSD (uses the Linux hash value,
since the C API surface is identical for X11-based BSD builds).

--- cef/tools/make_api_versions_header.orig
+++ cef/tools/make_api_versions_header.py
@@ -34,7 +34,7 @@
 #define CEF_API_HASH_{version} "$WINDOWS$"
 #elif defined(OS_MAC)
 #define CEF_API_HASH_{version} "$MAC$"
-#elif defined(OS_LINUX)
+#elif defined(OS_LINUX) || defined(OS_BSD)
 #define CEF_API_HASH_{version} "$LINUX$"
 #endif
 """
