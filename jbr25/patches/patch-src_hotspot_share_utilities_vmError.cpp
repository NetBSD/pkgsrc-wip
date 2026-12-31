$NetBSD$

JBR 25.0.2's crash-report helper print_process_memory_usage_platform()
is only defined for Linux/Windows/macOS, so the call in
VMError::print_process_memory_usage() fails to compile on BSD
("not declared in this scope").  Add a BSD variant reporting the
system-wide total physical memory (the BSD port has no per-process RSS
query; os::rss() is macOS-only).

--- src/hotspot/share/utilities/vmError.cpp.orig	2026-12-22 09:32:48.286419949 +0300
+++ src/hotspot/share/utilities/vmError.cpp	2026-12-22 09:32:48.289958840 +0300
@@ -2448,6 +2448,16 @@
 }
 #endif
 
+#if defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__)
+static void print_process_memory_usage_platform(outputStream *st)
+{
+  // The BSD port has no per-process RSS query (os::rss() is macOS-only),
+  // so the crash report can only show the system-wide total.
+  ssize_t phys_total_kb = os::physical_memory() / K;
+  st->print_cr("Total physical memory: %zdK", phys_total_kb);
+}
+#endif
+
 void VMError::print_process_memory_usage(outputStream *st)
 {
   st->print_cr("Process memory usage:");
