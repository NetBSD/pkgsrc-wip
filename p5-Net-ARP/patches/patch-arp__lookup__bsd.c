$NetBSD$

Guard RTF_LLINFO usage since NetBSD removed it from the routing table.

--- arp_lookup_bsd.c.orig	2026-12-24 02:39:45.037327281 +0000
+++ arp_lookup_bsd.c
@@ -48,12 +48,17 @@ int arp_lookup_bsd(const char *dev, cons
   strncpy(mac,"unknown", HEX_HW_ADDR_LEN);
   mac[HEX_HW_ADDR_LEN-1] = '\0';
 
-  mib[0] = CTL_NET;
-  mib[1] = PF_ROUTE;
-  mib[2] = 0;
-  mib[3] = AF_INET;
-  mib[4] = NET_RT_FLAGS;
-  mib[5] = RTF_LLINFO;
+	#ifdef RTF_LLINFO
+  	mib[0] = CTL_NET;
+  	mib[1] = PF_ROUTE;
+  	mib[2] = 0;
+  	mib[3] = AF_INET;
+  	mib[4] = NET_RT_FLAGS;
+  	mib[5] = RTF_LLINFO;
+  	/* existing mib[5] = RTF_LLINFO; and sysctl loop */
+	#else
+  	return -1;
+	#endif
 
   /* Retrieve routing table */
 
