$NetBSD$

Use net/if_ether.h on NetBSD.

--- ARP.xs.orig	2022-05-11 07:33:44.000000000 +0000
+++ ARP.xs
@@ -26,7 +26,11 @@ See the GNU General Public License for m
 #include <stdlib.h>          
 #include <string.h>          
 #include <errno.h>           
-#include <net/ethernet.h>    
+#ifdef __NetBSD__
+#include <net/if_ether.h>
+#else
+#include <net/ethernet.h>
+#endif
 #ifdef BSD
 #include <netinet/if_ether.h>
 #else
