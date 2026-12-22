$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- content/utility/on_device_model/on_device_model_sandbox_init.h.orig	2026-12-22 18:37:26.883561429 +0000
+++ content/utility/on_device_model/on_device_model_sandbox_init.h
@@ -42,7 +42,11 @@ bool WasPreSandboxInitCalled();
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 void AddSandboxLinuxOptions(sandbox::policy::SandboxLinux::Options& options);
 
+// Starts the syscall broker and preloads GPU libraries. When
+// `run_pre_sandbox_init` is true, also calls `PreSandboxInit()` after forking
+// the broker so driver-warming threads are not present during fork.
 [[nodiscard]] bool PreSandboxHook(
+    bool run_pre_sandbox_init,
     sandbox::policy::SandboxLinux::Options options);
 #endif
 
