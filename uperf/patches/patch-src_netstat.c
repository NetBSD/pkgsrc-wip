$NetBSD$

Add NetBSD support.

--- src/netstat.c.orig	2026-12-04 18:09:58.825039772 +0000
+++ src/netstat.c
@@ -309,7 +309,7 @@ netstat_snap(int snaptype)
 }
 #endif /* UPERF_LINUX */
 
-#if defined(UPERF_FREEBSD) || defined(UPERF_DARWIN)
+#if defined(UPERF_FREEBSD) || defined(UPERF_NETBSD) || defined(UPERF_DARWIN)
 
 #ifdef UPERF_FREEBSD
 /*
@@ -319,6 +319,11 @@ netstat_snap(int snaptype)
 #define	NETSTAT_DEV	"/usr/bin/netstat -bi | grep Link"
 #define	NETSTAT_SEP	" "
 #define	NETSTAT_ADDRLEN	17
+#elifdef UPERF_NETBSD
+#define	NETSTAT_HDR	"/usr/bin/netstat -bi"
+#define	NETSTAT_DEV	"/usr/bin/netstat -bi | grep Link"
+#define	NETSTAT_SEP	" "
+#define	NETSTAT_ADDRLEN	17
 #else
 /* UPERF_DARWIN */
 #define	NETSTAT_HDR	"/usr/sbin/netstat -bi"
