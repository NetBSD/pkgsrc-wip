$NetBSD$

* Part of patchset to build chromium on NetBSD
* Based on OpenBSD's chromium patches, and
  pkgsrc's qt5-qtwebengine patches

--- content/renderer/renderer_blink_platform_impl.cc.orig
+++ content/renderer/renderer_blink_platform_impl.cc
@@ -286,11 +286,13 @@
                                               base::ThreadType thread_type) {
   // TODO: both of the usages of this method could just be switched to use
   // base::PlatformThread::SetCurrentThreadType().
+#if !BUILDFLAG(IS_BSD)
   if (SandboxedProcessThreadTypeHandler* sandboxed_process_thread_type_handler =
           SandboxedProcessThreadTypeHandler::Get()) {
     sandboxed_process_thread_type_handler->HandleThreadTypeChange(thread_id,
                                                                   thread_type);
   }
+#endif  // !BUILDFLAG(IS_BSD)
 }
 #endif
 
