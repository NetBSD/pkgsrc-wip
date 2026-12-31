$NetBSD$

Avoid conflict with NetBSD libc's hmac().

--- lib/digest.h.orig	2026-12-29 22:18:19.000000000 +0000
+++ lib/digest.h
@@ -27,7 +27,7 @@ void digest_text(int alg, const void *data, size_t len
 
 /* HMAC of data with key and alg, into out (64 bytes room): its length,
  * -1 for another algorithm */
-int hmac(const char *alg, const void *key, size_t klen, const void *data,
+int soie_hmac(const char *alg, const void *key, size_t klen, const void *data,
 	size_t len, uint8_t *out);
 
 /* PBKDF2 with HMAC-alg, iter iterations, dklen bytes into out: 0, -1
