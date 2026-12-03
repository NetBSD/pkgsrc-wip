$NetBSD$

Add default ssl path and cert for NetBSD

--- systems/pure-tls-20261112-17da78e/src/context.lisp.orig	2026-12-03 02:18:11.497498288 +0000
+++ systems/pure-tls-20261112-17da78e/src/context.lisp
@@ -488,6 +488,7 @@ rewritten in place, as rotating a root may do."
                  "/etc/pki/tls/certs/ca-bundle.crt"        ; RHEL/CentOS
                  "/etc/ssl/ca-bundle.pem"                   ; OpenSUSE
                  "/usr/local/share/certs/ca-root-nss.crt"  ; FreeBSD
+                 "/etc/openssl/cert.pem"                    ; NetBSD
                  "/etc/ssl/cert.pem"                        ; macOS
                  "/usr/local/etc/openssl/cert.pem"          ; Homebrew OpenSSL
                  "/usr/local/etc/openssl@1.1/cert.pem"      ; Homebrew OpenSSL 1.1
@@ -498,7 +499,8 @@ rewritten in place, as rotating a root may do."
           (make-trust-store-from-sources path nil)))))
   ;; Try directory-based stores
   (let ((dirs '("/etc/ssl/certs"
-                "/etc/pki/tls/certs")))
+                "/etc/pki/tls/certs"
+                "/etc/openssl/certs")))
     (dolist (dir dirs)
       (when (probe-file dir)
         (return-from load-unix-trust-store
