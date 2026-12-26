$NetBSD$

See https://github.com/rust-lang/rust/issues/168214

--- compiler/rustc_data_structures/src/lib.rs.orig	2026-12-25 21:12:54.907376140 +0000
+++ compiler/rustc_data_structures/src/lib.rs
@@ -12,6 +12,7 @@
 #![allow(rustc::potential_query_instability)]
 #![cfg_attr(bootstrap, feature(pattern_type_macro))]
 #![cfg_attr(bootstrap, feature(ptr_alignment_type))]
+#![cfg_attr(bootstrap, feature(unwrap_infallible))]
 #![cfg_attr(test, feature(test))]
 #![deny(unsafe_op_in_unsafe_fn)]
 #![feature(allocator_ext)]
