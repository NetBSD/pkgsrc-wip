$NetBSD$

Report process memory on NetBSD.

Memory accounting was gated on Linux only, so NetBSD silently fell back to
a stub returning all-None and every memory figure read as zero. Dispatch to
the new NetBSD implementation instead.

--- crates/jcode-base/src/process_memory.rs.orig	2026-12-03 11:57:47.283566982 +0000
+++ crates/jcode-base/src/process_memory.rs
@@ -228,7 +228,10 @@ fn windows_memory_snapshot(rss: u64, peak_rss: u64, pr
     }
 }
 
-#[cfg(not(any(target_os = "linux", windows)))]
+#[cfg(target_os = "netbsd")]
+pub use crate::process_memory_netbsd::snapshot_with_source;
+
+#[cfg(not(any(target_os = "linux", target_os = "netbsd", windows)))]
 pub fn snapshot_with_source(source: impl Into<String>) -> ProcessMemorySnapshot {
     let source = source.into();
     logging::debug(&format!(
@@ -721,7 +724,7 @@ fn parse_retention_trim_threshold(value: Option<&str>)
     }
 }
 
-fn record_snapshot(source: String, snapshot: ProcessMemorySnapshot) {
+pub(crate) fn record_snapshot(source: String, snapshot: ProcessMemorySnapshot) {
     let Ok(mut history) = memory_history().lock() else {
         logging::error("process memory history lock poisoned; dropping snapshot");
         return;
