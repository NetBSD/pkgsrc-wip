$NetBSD$

<netinet/in.h> is needed for IPPROTO_UDP.

--- statsd.c.orig	2026-12-06 11:39:12.947415784 +0000
+++ statsd.c
@@ -24,6 +24,7 @@
 #include <sys/types.h>
 #include <sys/socket.h>
 #include <netdb.h>
+#include <netinet/in.h>
 
 #include "acarsdec.h"
 #include "statsd.h"
