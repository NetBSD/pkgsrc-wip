$NetBSD$

NetBSD has no uselocale(); use the LC_C_LOCALE constant directly.
(Ported from the lang/openjdk25 battleblow patch.)

--- src/java.desktop/unix/native/libpipewire/include/spa/utils/string.h.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.desktop/unix/native/libpipewire/include/spa/utils/string.h	2026-12-15 12:24:19.548127030 +0300
@@ -269,14 +269,20 @@
 #endif
     float v;
 #ifndef __LOCALE_C_ONLY
+#if !defined(__NetBSD__)
     if (SPA_UNLIKELY(locale == NULL))
         locale = newlocale(LC_ALL_MASK, "C", NULL);
     prev = uselocale(locale);
+#else
+    prev = LC_C_LOCALE;
+#endif
 #endif
     v = strtof(str, endptr);
 #ifndef __LOCALE_C_ONLY
+#if !defined(__NetBSD__)
     uselocale(prev);
 #endif
+#endif
     return v;
 }
 
@@ -319,14 +325,20 @@
 #endif
     double v;
 #ifndef __LOCALE_C_ONLY
+#if !defined(__NetBSD__)
     if (SPA_UNLIKELY(locale == NULL))
         locale = newlocale(LC_ALL_MASK, "C", NULL);
     prev = uselocale(locale);
+#else
+    prev = LC_C_LOCALE;
+#endif
 #endif
     v = strtod(str, endptr);
 #ifndef __LOCALE_C_ONLY
+#if !defined(__NetBSD__)
     uselocale(prev);
 #endif
+#endif
     return v;
 }
 
