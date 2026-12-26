$NetBSD$

See https://github.com/rust-lang/rust/issues/168214

--- compiler/rustc_arena/src/lib.rs.orig	2026-12-25 21:12:21.585683777 +0000
+++ compiler/rustc_arena/src/lib.rs
@@ -10,6 +10,7 @@
 // tidy-alphabetical-start
 #![allow(clippy::mut_from_ref)] // Arena allocators are one place where this pattern is fine.
 #![allow(internal_features)]
+#![cfg_attr(bootstrap, feature(unwrap_infallible))]
 #![cfg_attr(test, feature(test))]
 #![deny(unsafe_op_in_unsafe_fn)]
 #![doc(test(no_crate_inject, attr(deny(warnings))))]
