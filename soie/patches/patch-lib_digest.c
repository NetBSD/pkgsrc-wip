$NetBSD$

Avoid conflict with NetBSD libc's hmac().

--- lib/digest.c.orig	2026-12-29 22:18:19.000000000 +0000
+++ lib/digest.c
@@ -333,7 +333,7 @@ static void hmac_run(const struct hmac *h, const uint8
 	hash(h->a, h->out, h->a->bs, in, h->a->len, out);
 }
 
-int hmac(const char *alg, const void *key, size_t klen, const void *data,
+int soie_hmac(const char *alg, const void *key, size_t klen, const void *data,
 	size_t len, uint8_t *out)
 {
 	struct hmac h;
