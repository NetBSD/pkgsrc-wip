$NetBSD$

Avoid ctype(3) abuses.

--- libacars/arinc.c.orig	2026-12-06 13:39:37.911835317 +0000
+++ libacars/arinc.c
@@ -90,7 +90,7 @@ static bool is_numeric_or_uppercase(char const *str, s
 static bool is_numeric_or_uppercase(char const *str, size_t len) {
 	if(!str) return false;
 	for(size_t i = 0; i < len; i++) {
-		if((!isupper(str[i]) && !isdigit(str[i])) || str[i] == '\0') {
+		if((!isupper((unsigned char)str[i]) && !isdigit((unsigned char)str[i])) || str[i] == '\0') {
 			return false;
 		}
 	}
