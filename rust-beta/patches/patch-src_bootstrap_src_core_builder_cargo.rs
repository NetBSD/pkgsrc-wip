$NetBSD$

Find external libunwind and libLLVM in pkgsrc (not just Linux).
Use @PREFIX@ in rpath.

--- src/bootstrap/src/core/builder/cargo.rs.orig	2026-12-25 17:56:20.462310638 +0000
+++ src/bootstrap/src/core/builder/cargo.rs
@@ -360,7 +360,7 @@ impl Cargo {
                 && !target.contains("xous")
             {
                 self.rustflags.arg("-Clink-args=-Wl,-z,origin");
-                Some(format!("-Wl,-rpath,$ORIGIN/../{libdir}"))
+                Some(format!("-Wl,-rpath,@PREFIX@/lib"))
             } else {
                 None
             };
@@ -1537,6 +1537,9 @@ impl Builder<'_> {
             _ if self.config.rust_optimize.is_release() => Some("release"),
             _ => Some("dev"),
         };
+
+        // added for pkgsrc libunwind or external LLVM
+        rustflags.arg("-Clink-args=-Wl,-rpath,@PREFIX@/lib,-L@PREFIX@/lib");
 
         Cargo {
             command: cargo,
