$NetBSD$

NetBSD has no <net/ethernet.h> (FreeBSD/macOS header); the
ethernet definitions live in <net/if_ether.h>. Split the BSD
include block per-OS exactly as jdk25u (lang/openjdk25) does:
__NetBSD__ gets <net/if_ether.h>, and drop the redundant
sin6_scope_id assignment (getifaddrs already fills it on BSD).

--- src/java.base/unix/native/libnet/NetworkInterface.c.orig
+++ src/java.base/unix/native/libnet/NetworkInterface.c
@@ -37,12 +37,25 @@
 #include <strings.h>
 #endif
 
-#if defined(_ALLBSD_SOURCE)
+#if defined(__APPLE__)
 #include <net/ethernet.h>
 #include <net/if_dl.h>
 #include <ifaddrs.h>
 #endif
 
+#if defined(_BSDONLY_SOURCE)
+#if defined(__FreeBSD__)
+#include <net/ethernet.h>
+#include <net/if_var.h>
+#elif defined(__OpenBSD__)
+#include <netinet/if_ether.h>
+#elif defined(__NetBSD__)
+#include <net/if_ether.h>
+#endif /* __FreeBSD __ */
+#include <net/if_dl.h>
+#include <ifaddrs.h>
+#endif /* _BSDONLY_SOURCE */
+
 #include "net_util.h"
 
 #include "java_net_InetAddress.h"
@@ -1746,10 +1759,6 @@
         if (ifa->ifa_addr == NULL || ifa->ifa_addr->sa_family != AF_INET6)
             continue;
 
-        // set scope ID to interface index
-        ((struct sockaddr_in6 *)ifa->ifa_addr)->sin6_scope_id =
-            getIndex(sock, ifa->ifa_name);
-
         // add interface to the list
         ifs = addif(env, sock, ifa->ifa_name, ifs, ifa->ifa_addr, NULL,
                     AF_INET6,
