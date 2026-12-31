$NetBSD$

NetBSD/OpenBSD getaddrinfo has no AI_V4MAPPED/AI_ALL; set AI_PASSIVE only there (jdk25u).

--- src/jdk.jdwp.agent/share/native/libdt_socket/socketTransport.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/jdk.jdwp.agent/share/native/libdt_socket/socketTransport.c	2026-07-24 20:22:09.000000000 +0300
@@ -388,7 +388,11 @@
          * pass hostname == NULL to getaddrinfo.
          */
         hints.ai_family = allowOnlyIPv4 ? AF_INET : AF_INET6;
+#if defined(__OpenBSD__) || defined(__NetBSD__)
+        hints.ai_flags |= AI_PASSIVE;
+#else
         hints.ai_flags |= AI_PASSIVE | (allowOnlyIPv4 ? 0 : AI_V4MAPPED | AI_ALL);
+#endif
         address = NULL;
     }
 
