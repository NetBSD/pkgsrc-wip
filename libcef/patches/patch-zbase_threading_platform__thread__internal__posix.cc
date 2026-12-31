$NetBSD$

* Part of patchset to build chromium on NetBSD
* Based on OpenBSD's chromium patches, and
  pkgsrc's qt5-qtwebengine patches

--- base/threading/platform_thread_internal_posix.cc.orig
+++ base/threading/platform_thread_internal_posix.cc
@@ -16,6 +16,11 @@
 namespace base::internal {
 
 ThreadType NiceValueToThreadTypeForTest(int nice_value) {
+#if BUILDFLAG(IS_BSD)
+  // The nice-value map is Linux-specific and undefined on BSD.
+  NOTIMPLEMENTED();
+  return ThreadType::kBackground;
+#else
   // Try to find a priority that best describes |nice_value|. If there isn't
   // an exact match, this method returns the closest priority whose nice value
   // is higher (lower priority) than |nice_value|.
@@ -28,6 +33,7 @@
   // Reaching here means |nice_value| is more than any of the defined
   // priorities. The lowest priority is suitable in this case.
   return ThreadType::kBackground;
+#endif
 }
 
 int GetCurrentThreadNiceValue() {
