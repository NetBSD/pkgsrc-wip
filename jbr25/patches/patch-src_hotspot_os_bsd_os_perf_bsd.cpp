$NetBSD$

NetBSD only knows the v1 interface-list sysctl (NET_RT_IFLIST) and
message types (RTM_IFINFO); if_msghdr2 does not exist there.

--- src/hotspot/os/bsd/os_perf_bsd.cpp.orig	2026-12-15 12:21:08.440093827 +0300
+++ src/hotspot/os/bsd/os_perf_bsd.cpp	2026-12-15 12:35:58.359465993 +0300
@@ -39,6 +39,16 @@
   #include <net/if_dl.h>
   #include <net/route.h>
   #include <sys/times.h>
+#else
+  #include <sys/sysctl.h>
+  #include <sys/socket.h>
+  #include <net/if.h>
+  #include <net/if_dl.h>
+  #include <net/route.h>
+  // NetBSD (and the other non-Apple BSDs) only know the v1
+  // interface-list sysctl and message types.
+  #define NET_RT_IFLIST2 NET_RT_IFLIST
+  #define RTM_IFINFO2    RTM_IFINFO
 #endif
 
 static const double NANOS_PER_SEC = 1000000000.0;
@@ -443,8 +453,12 @@
       continue;
     }
 
+#if defined(__APPLE__)
     if_msghdr2* msghdr2 = reinterpret_cast<if_msghdr2*>(msghdr);
     sockaddr_dl* sockaddr = reinterpret_cast<sockaddr_dl*>(msghdr2 + 1);
+#else
+    sockaddr_dl* sockaddr = reinterpret_cast<sockaddr_dl*>(msghdr + 1);
+#endif
 
     // The interface name is not necessarily NUL-terminated
     char name_buf[128];
@@ -452,8 +466,13 @@
     strncpy(name_buf, sockaddr->sdl_data, name_len);
     name_buf[name_len] = '\0';
 
+#if defined(__APPLE__)
     uint64_t bytes_in = msghdr2->ifm_data.ifi_ibytes;
     uint64_t bytes_out = msghdr2->ifm_data.ifi_obytes;
+#else
+    uint64_t bytes_in = msghdr->ifm_data.ifi_ibytes;
+    uint64_t bytes_out = msghdr->ifm_data.ifi_obytes;
+#endif
 
     NetworkInterface* cur = new NetworkInterface(name_buf, bytes_in, bytes_out, ret);
     ret = cur;
