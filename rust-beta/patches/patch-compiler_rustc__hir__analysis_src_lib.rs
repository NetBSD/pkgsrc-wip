$NetBSD$

See https://github.com/rust-lang/rust/issues/168214

--- compiler/rustc_hir_analysis/src/lib.rs.orig	2026-12-25 21:13:55.983009358 +0000
+++ compiler/rustc_hir_analysis/src/lib.rs
@@ -56,6 +56,7 @@ This API is completely unstable and subject to change.
 */
 
 // tidy-alphabetical-start
+#![cfg_attr(bootstrap, feature(unwrap_infallible))]
 #![feature(default_field_values)]
 #![feature(gen_blocks)]
 #![feature(iter_intersperse)]
