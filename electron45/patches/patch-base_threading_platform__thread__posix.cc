$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- base/threading/platform_thread_posix.cc.orig	2026-12-29 16:56:41.433290275 +0000
+++ base/threading/platform_thread_posix.cc
@@ -104,6 +104,17 @@ void* ThreadFunc(void* params) {
     // threads.
     PlatformThread::SetDefaultThreadType(thread_params->thread_type);
 #endif
+
+    // Threads also inherit the floating-point environment (e.g. MXCSR on x86,
+    // FPCR on ARM) of the thread that created them. If that thread temporarily
+    // changed it, e.g. enabled flush-to-zero inside an audio rendering
+    // DenormalDisabler scope, the new thread would keep the non-default state
+    // for its whole lifetime. That breaks code that runs on it and relies on
+    // IEEE-754 semantics, such as V8 compile jobs on thread pool workers
+    // (https://crbug.com/578297817). Start all threads with the default
+    // floating-point environment.
+    const int fesetenv_result = std::fesetenv(FE_DFL_ENV);
+    DCHECK_EQ(fesetenv_result, 0);
   }
 
   ThreadIdNameManager::GetInstance()->RegisterThread(
