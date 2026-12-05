$NetBSD$

Allow build when AI_V4MAPPED is not defined (e.g. NetBSD).

--- src/tds/login.c.orig	2026-12-05 04:12:16.035720736 +0000
+++ src/tds/login.c
@@ -842,7 +842,11 @@ tds_get_spn(TDSSOCKET *tds)
 		hints.ai_family = AF_UNSPEC;
 		hints.ai_socktype = SOCK_STREAM;
 		/* do not use AI_FQDN, Windows does not allow it with AI_CANONNAME */
+#ifdef AI_V4MAPPED
 		hints.ai_flags = AI_V4MAPPED | AI_ADDRCONFIG | AI_CANONNAME;
+#else
+		hints.ai_flags = AI_ADDRCONFIG|AI_CANONNAME|AI_FQDN;
+#endif
 		res = getaddrinfo(server_name, NULL, &hints, &addrs);
 		if (res) {
 			/* some versions of Windows do not support V4MAPPED and ADDRCONFIG, try without them */
