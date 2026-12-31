$NetBSD$

Provenance: OpenBSD socketvar.h include and refined SocketException message, as jdk25u.

--- src/java.base/unix/native/libnet/net_util_md.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.base/unix/native/libnet/net_util_md.c	2026-07-24 20:22:09.000000000 +0300
@@ -40,6 +40,10 @@
 #include <sys/sysctl.h>
 #endif
 
+#ifdef __OpenBSD__
+#include <sys/socketvar.h>
+#endif
+
 #include "jvm.h"
 #include "net_util.h"
 
@@ -282,7 +286,7 @@
     } else {
         jint address;
         if (family != java_net_InetAddress_IPv4) {
-            JNU_ThrowByName(env, JNU_JAVANETPKG "SocketException", "Protocol family unavailable");
+            JNU_ThrowByName(env, JNU_JAVANETPKG "SocketException", "IPv6 protocol family unavailable");
             return -1;
         }
         address = getInetAddress_addr(env, iaObj);
