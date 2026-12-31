$NetBSD$

Skip the setlocale NULL check on _BSDONLY_SOURCE, handle sysinfo(SI_ISALIST)
failure, and prefer IPv4 on OpenBSD (jdk25u).

--- src/java.base/unix/native/libjava/java_props_md.c.orig	2026-12-22 08:37:35.807269431 +0300
+++ src/java.base/unix/native/libjava/java_props_md.c	2026-12-22 08:37:35.810772215 +0300
@@ -106,7 +106,7 @@
     lc = setlocale(cat, NULL);
 #endif
 
-#ifndef __linux__
+#if !defined(__linux__) && !defined(_BSDONLY_SOURCE)
     if (lc == NULL) {
         return 0;
     }
@@ -384,12 +384,20 @@
     /* patches/service packs installed */
     sprops.patch_level = NULL;      // leave it undefined
 
+#ifdef __OpenBSD__
+    sprops.java_net_preferIPv4Stack = "true";
+#endif
+
 #ifdef SI_ISALIST
     /* supported instruction sets */
     {
         char list[258];
-        sysinfo(SI_ISALIST, list, sizeof(list));
-        sprops.cpu_isalist = strdup(list);
+        int ret = sysinfo(SI_ISALIST, list, sizeof(list));
+        if (ret == 0) {
+            sprops.cpu_isalist = strdup(list);
+        } else {
+            sprops.cpu_isalist = NULL;
+        }
     }
 #else
     sprops.cpu_isalist = NULL;
