$NetBSD$

Add support for Guile 3.0.12's new neg primcall

--- module/hoot/backend.scm.orig	2026-10-27 18:01:28.000000000 +0000
+++ module/hoot/backend.scm
@@ -1201,6 +1201,14 @@
               '((local.get $i0) (local.get $i1) (call $fixnum-mul))
               `(,@(push-source src)
                 (call $mul))))
+            (('neg #f x)
+             (compile-fixnum-fast-path
+              x scm-block-type
+              '((i32.const 0) (local.get $i0) (call $fixnum-sub))
+              `((i32.const -2)
+                (ref.i31)
+                ,@(push-source src)
+                (call $mul))))
             (('mul/immediate y x)
              (compile-fixnum-fast-path
               x scm-block-type
