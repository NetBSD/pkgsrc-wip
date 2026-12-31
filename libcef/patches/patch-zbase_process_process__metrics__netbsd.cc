$NetBSD$

* Part of patchset to build chromium on NetBSD
* Based on OpenBSD's chromium patches, and
  pkgsrc's qt5-qtwebengine patches

--- base/process/process_metrics_netbsd.cc.orig
+++ base/process/process_metrics_netbsd.cc
@@ -136,6 +136,12 @@
   return false;
 }
 
+ByteSize SystemMemoryInfo::GetAvailablePhysicalMemory() const {
+  // GetSystemMemoryInfo() is not implemented on BSD, so |available| and |free|
+  // hold their default (zero) values; this mirrors the Linux fallback.
+  return available.is_positive() ? available : free;
+}
+
 bool GetSystemDiskInfo(SystemDiskInfo* diskinfo) {
   NOTIMPLEMENTED();
   return false;
