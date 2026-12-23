$NetBSD$

Don't load terminal.so at build time, do it at runtime so the running
lem gets the lib

--- extensions/terminal/ffi.lisp.orig	2026-12-23 01:13:20.785471993 +0000
+++ extensions/terminal/ffi.lisp
@@ -13,8 +13,9 @@
 (cffi:define-foreign-library terminal
   (:unix "terminal.so"))
 
-(ignore-errors
-  (cffi:use-foreign-library terminal))
+(uiop:register-image-restore-hook
+  (lambda ()
+    (ignore-errors (cffi:use-foreign-library terminal))))
 
 (defconstant VTERM_KEY_NONE 0)
 (defconstant VTERM_KEY_ENTER 1)
