$NetBSD$

Can't use quicklisp in pkgsrc because it always downloads.

--- scripts/build-ncurses.lisp.orig	2025-07-15 13:22:07.000000000 +0000
+++ scripts/build-ncurses.lisp
@@ -1,4 +1,4 @@
-(ql:quickload :lem-ncurses)
+(asdf:load-system :lem-ncurses)
 
 (lem:init-at-build-time)
 
