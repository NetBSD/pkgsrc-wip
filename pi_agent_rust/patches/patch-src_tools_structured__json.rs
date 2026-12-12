$NetBSD$

Fix build with non-nightly rust.

--- src/tools/structured_json.rs.orig	2026-12-12 15:59:25.279844851 +0000
+++ src/tools/structured_json.rs
@@ -672,7 +672,7 @@ fn query_funs() -> impl Iterator<Item = native::Fun<Qu
                 .into_iter()
                 .map(native::run),
         )
-        .chain(replacements.into_vec().into_iter().map(native::run))
+        .chain(replacements.into_vec().into_iter().map(|f| native::run::<QueryData>(f)))
 }
 
 fn tabular_value(value: &Val, tsv: bool) -> jaq_json::ValR {
