$NetBSD$

Add OpenBSD/NetBSD fallback defines for source-specific multicast (IP_ADD_SOURCE_MEMBERSHIP, struct ip_mreq_source, MCAST_JOIN_SOURCE_GROUP), gate blockOrUnblock4/6 on _ALLBSD_SOURCE and extend the IPV6_ADD_MEMBERSHIP fallback to BSD (jdk25u).

--- src/java.base/unix/native/libnio/ch/Net.c.orig	2025-08-12 20:15:36.000000000 +0300
+++ src/java.base/unix/native/libnio/ch/Net.c	2026-07-24 20:22:09.000000000 +0300
@@ -1,5 +1,5 @@
 /*
- * Copyright (c) 2001, 2025, Oracle and/or its affiliates. All rights reserved.
+ * Copyright (c) 2001, 2026, Oracle and/or its affiliates. All rights reserved.
  * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
  *
  * This code is free software; you can redistribute it and/or modify it
@@ -62,15 +62,39 @@
 #endif
 
 /**
- * IPV6_ADD_MEMBERSHIP/IPV6_DROP_MEMBERSHIP may not be defined on OSX and AIX
+ * IPV6_ADD_MEMBERSHIP/IPV6_DROP_MEMBERSHIP may not be defined on OSX, BSD and AIX
  */
-#if defined(__APPLE__) || defined(_AIX)
+#if defined(_ALLBSD_SOURCE) || defined(_AIX)
   #ifndef IPV6_ADD_MEMBERSHIP
     #define IPV6_ADD_MEMBERSHIP     IPV6_JOIN_GROUP
     #define IPV6_DROP_MEMBERSHIP    IPV6_LEAVE_GROUP
   #endif
 #endif
 
+#if defined(__OpenBSD__) || defined(__NetBSD__)
+  #ifndef IP_ADD_SOURCE_MEMBERSHIP
+    #define IP_ADD_SOURCE_MEMBERSHIP        70   /* join a source-specific group */
+    #define IP_DROP_SOURCE_MEMBERSHIP       71   /* drop a single source */
+
+    struct ip_mreq_source {
+        struct in_addr  imr_multiaddr;  /* IP multicast address of group */
+        struct in_addr  imr_interface;  /* local IP address of interface */
+        struct in_addr  imr_sourceaddr; /* IP address of source */
+    };
+  #endif
+
+  #ifndef MCAST_JOIN_SOURCE_GROUP
+    #define MCAST_JOIN_SOURCE_GROUP         82   /* join a source-specific group */
+    #define MCAST_LEAVE_SOURCE_GROUP        83   /* leave a single source */
+
+    struct group_source_req {
+        uint32_t                gsr_interface;  /* interface index */
+        struct sockaddr_storage gsr_group;      /* group address */
+        struct sockaddr_storage gsr_source;     /* source address */
+    };
+  #endif
+#endif
+
 #define COPY_INET6_ADDRESS(env, source, target) \
     (*env)->GetByteArrayRegion(env, source, 0, 16, target)
 
@@ -266,6 +290,7 @@
         return handleSocketError(env, errno);
     }
 
+#ifndef __OpenBSD__
     /*
      * If IPv4 is available, disable IPV6_V6ONLY to ensure dual-socket support.
      */
@@ -280,6 +305,7 @@
             return -1;
         }
     }
+#endif
 
     if (reuse) {
         int arg = 1;
@@ -699,7 +725,7 @@
 Java_sun_nio_ch_Net_blockOrUnblock4(JNIEnv *env, jobject this, jboolean block, jobject fdo,
                                     jint group, jint interf, jint source)
 {
-#ifdef __APPLE__
+#if defined(_ALLBSD_SOURCE)
     /* no IPv4 exclude-mode filtering for now */
     return IOS_UNAVAILABLE;
 #else
@@ -776,7 +802,7 @@
 Java_sun_nio_ch_Net_blockOrUnblock6(JNIEnv *env, jobject this, jboolean block, jobject fdo,
                                     jbyteArray group, jint index, jbyteArray source)
 {
-#ifdef __APPLE__
+#if defined(_ALLBSD_SOURCE)
     /* no IPv6 exclude-mode filtering for now */
     return IOS_UNAVAILABLE;
 #else
@@ -929,13 +955,13 @@
         errno = 0;
         result = getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &n);
         if (result < 0) {
-            handleSocketError(env, errno);
+            handleSocketErrorWithMessage(env, errno, "getsockopt failed");
             return JNI_FALSE;
         } else if (error) {
-            handleSocketError(env, error);
+            handleSocketErrorWithMessage(env, error, "connect failed");
             return JNI_FALSE;
         } else if ((poller.revents & POLLHUP) != 0) {
-            handleSocketError(env, ENOTCONN);
+            handleSocketErrorWithMessage(env, ENOTCONN, "peer closed connection after accepting");
             return JNI_FALSE;
         }
         // connected
