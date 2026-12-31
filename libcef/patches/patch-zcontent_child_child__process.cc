$NetBSD$

* Part of patchset to build chromium on NetBSD
* Based on OpenBSD's chromium patches, and
  pkgsrc's qt5-qtwebengine patches

--- content/child/child_process.cc.orig
+++ content/child/child_process.cc
@@ -210,6 +210,7 @@
     return;
   }
 
+#if !BUILDFLAG(IS_BSD)
   // The SandboxedProcessThreadTypeHandler isn't created in
   // in --single-process mode or if certain base::Features are disabled. See
   // instances of SandboxedProcessThreadTypeHandler::Create() for more details.
@@ -218,6 +219,7 @@
     sandboxed_process_thread_type_handler->HandleThreadTypeChange(
         io_thread_->GetThreadId(), base::ThreadType::kPresentation);
   }
+#endif  // !BUILDFLAG(IS_BSD)
 }
 #endif
 
