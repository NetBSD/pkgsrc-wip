$NetBSD$

Don't use -ldl on NetBSD

--- tools/winegcc/winegcc.c.orig	2026-10-30 20:52:31.000000000 +0000
+++ tools/winegcc/winegcc.c
@@ -1413,7 +1413,9 @@ static void build(struct strarray input_
 
     if (!nostdlib && !is_pe)
     {
+#if !defined(__NetBSD__)
 	strarray_add(&link_args, "-ldl");
+#endif
 	strarray_add(&link_args, "-lm");
 	strarray_add(&link_args, "-lc");
     }
