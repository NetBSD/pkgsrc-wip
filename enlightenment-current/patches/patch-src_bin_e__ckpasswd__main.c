$NetBSD$

--- src/bin/e_ckpasswd_main.c.orig	2026-11-29 22:10:50.043361655 +0000
+++ src/bin/e_ckpasswd_main.c
@@ -41,7 +41,7 @@ _check_auth(uid_t id, const char *guess)
 
 
 
-#elif defined(__FreeBSD__)
+#elif defined(__FreeBSD__) || defined(__NetBSD__)
 #include <security/pam_constants.h>
 
 static int
