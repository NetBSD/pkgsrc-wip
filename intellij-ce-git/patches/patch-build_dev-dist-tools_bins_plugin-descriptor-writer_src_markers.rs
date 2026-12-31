$NetBSD$

Accept netbsd as an OS id marker in plugin-descriptor-writer (OsFamily has no member for NetBSD).

--- build/dev-dist-tools/bins/plugin-descriptor-writer/src/markers.rs
+++ build/dev-dist-tools/bins/plugin-descriptor-writer/src/markers.rs
@@ -8,8 +8,9 @@
 
 use anyhow::{Result, bail};
 
-/// `OsFamily.osId` (`OsFamily.kt:25-27`), which is also `BuildOptions.OS_WINDOWS` and its two siblings.
-const OS_IDS: [&str; 3] = ["windows", "mac", "linux"];
+/// `OsFamily.osId` (`OsFamily.kt:25-27`), which is also `BuildOptions.OS_WINDOWS` and its two siblings, plus
+/// `netbsd`: the port's host OS, which `OsFamily` has no member for.
+const OS_IDS: [&str; 4] = ["windows", "mac", "linux", "netbsd"];
 
 /// `JvmArchitecture.marketplaceName` (`JvmArchitecture.kt:15-16`).
 const MARKETPLACE_ARCHITECTURES: [&str; 2] = ["x86_64", "arm64"];
