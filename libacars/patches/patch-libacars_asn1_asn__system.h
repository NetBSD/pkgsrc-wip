$NetBSD$

Properly include alloca(3) as defined in autoconf documentation.

--- libacars/asn1/asn_system.h.orig	2026-12-06 13:49:31.829787953 +0000
+++ libacars/asn1/asn_system.h
@@ -25,8 +25,21 @@
 #include <stdarg.h>	/* For va_start */
 #include <stddef.h>	/* for offsetof and ptrdiff_t */
 
-#ifdef	HAVE_ALLOCA_H
-#include <alloca.h>	/* For alloca(3) */
+/* For alloca(3) */
+#ifdef HAVE_ALLOCA_H
+#include <alloca.h>
+#elif !defined alloca
+#ifdef __GNUC__
+#define alloca __builtin_alloca
+#elif defined _MSC_VER
+#include <malloc.h>
+#define alloca _alloca
+#elif !defined HAVE_ALLOCA
+#ifdef  __cplusplus
+extern "C"
+#endif
+void *alloca (size_t);
+#endif
 #endif
 
 #ifdef	_WIN32
