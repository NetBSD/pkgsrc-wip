$NetBSD$

--- module/hoot/library.scm.orig	2026-12-09 18:40:12.337627158 +0000
+++ module/hoot/library.scm
@@ -442,14 +442,14 @@
                       #`(form ... . #,body)))
                  (((include filename ...) . clauses)
                   (and (symbolic-match? include)
-                       (and-map string? #'(filename ...)))
+                       (and-map string? (syntax->datum #'(filename ...))))
                   (lp #'clauses
                       exports
                       imports
                       (include-files (syntax->datum #'(filename ...)) body)))
                  (((include-ci filename ...) . clauses)
                   (and (symbolic-match? include-ci)
-                       (and-map string? #'(filename ...)))
+                       (and-map string? (syntax->datum #'(filename ...))))
                   (lp #'clauses
                       exports
                       imports
@@ -457,7 +457,7 @@
                       (include-files (syntax->datum #'(filename ...)) body)))
                  (((include-library-definitions filename ...) . clauses)
                   (and (symbolic-match? include-library-definitions)
-                       (and-map string? #'(filename ...)))
+                       (and-map string? #(syntax->datum #'(filename ...))))
                   (lp (include-files (syntax->datum #'(filename ...)) #'clauses)
                       exports
                       imports
