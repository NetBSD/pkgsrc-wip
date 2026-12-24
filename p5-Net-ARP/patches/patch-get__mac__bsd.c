$NetBSD$

Use net/if_ether.h on NetBSD.

--- get_mac_bsd.c.orig	2022-05-11 06:46:10.000000000 +0000
+++ get_mac_bsd.c
@@ -29,7 +29,11 @@ See the GNU General Public License for m
 
 #include <net/if_dl.h>
 #include <net/if_types.h>
+#ifdef __NetBSD__
+#include <net/if_ether.h>
+#else
 #include <net/ethernet.h>
+#endif
 #include "arp.h"
 
 int get_mac_bsd(const char *dev, char *mac)
