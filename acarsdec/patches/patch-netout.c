$NetBSD$

<netinet/in.h> is needed for IPPROTO_UDP.

--- netout.c.orig	2026-12-06 11:36:50.087398558 +0000
+++ netout.c
@@ -27,6 +27,7 @@
 #include <sys/socket.h>
 #include <time.h>
 #include <netdb.h>
+#include <netinet/in.h>
 #include <errno.h>
 
 #include "acarsdec.h"
