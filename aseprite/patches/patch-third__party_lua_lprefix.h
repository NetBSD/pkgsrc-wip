$NetBSD$

Provide LLONG_MAX.

--- third_party/lua/lprefix.h.orig
+++ third_party/lua/lprefix.h
@@ -15,6 +15,9 @@
 
 #if !defined(_XOPEN_SOURCE)
 #define _XOPEN_SOURCE           600
+#if defined(__NetBSD__)
+#define _NETBSD_SOURCE
+#endif
 #elif _XOPEN_SOURCE == 0
 #undef _XOPEN_SOURCE  /* use -D_XOPEN_SOURCE=0 to undefine it */
 #endif
