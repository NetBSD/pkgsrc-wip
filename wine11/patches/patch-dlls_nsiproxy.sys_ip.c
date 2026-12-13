$NetBSD$

Workaround unavailable consts in NetBSD

--- dlls/nsiproxy.sys/ip.c.orig	2026-11-01 03:06:13.476188007 +0000
+++ dlls/nsiproxy.sys/ip.c
@@ -1320,7 +1320,11 @@ static NTSTATUS ipv4_neighbour_enumerate
     }
 #elif defined(HAVE_SYS_SYSCTL_H)
     {
+#ifdef RTF_LLINFO      
         int mib[] = { CTL_NET, PF_ROUTE, 0, AF_INET, NET_RT_FLAGS, RTF_LLINFO }, sinarp_len;
+#else
+	int mib[] = { CTL_NET, PF_ROUTE, 0, AF_INET, NET_RT_FLAGS, 0 }, sinarp_len;
+#endif	
         size_t needed;
         char *buf = NULL, *lim, *next;
         struct rt_msghdr *rtm;
@@ -1616,7 +1620,9 @@ static NTSTATUS ipv4_forward_enumerate_a
             }
 
             /* Ignore gateway routes which are multicast */
+#ifdef RTF_MULTICAST	    
             if ((rtm->rtm_flags & RTF_GATEWAY) && (rtm->rtm_flags & RTF_MULTICAST)) continue;
+#endif
 
             entry.if_index = rtm->rtm_index;
             if (!convert_index_to_luid( entry.if_index, &entry.luid )) continue;
