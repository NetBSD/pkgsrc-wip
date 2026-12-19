$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- content/utility/utility_main.cc.orig	2026-12-19 17:11:03.387702360 +0000
+++ content/utility/utility_main.cc
@@ -306,9 +306,15 @@ int UtilityMain(MainFunctionParams param
     }
   }
 
+  // On Linux and ChromeOS, `PreSandboxInit()` is deferred to `PreSandboxHook()`
+  // so the broker process can be safely forked before driver warming spawns
+  // threads. Any threads spawned by `PreSandboxInit()` are then covered by
+  // Seccomp-BPF via TSYNC.
+#if !BUILDFLAG(IS_LINUX) && !BUILDFLAG(IS_CHROMEOS)
   if (utility_sub_type == on_device_model::mojom::OnDeviceModelService::Name_) {
     CHECK(on_device_model::PreSandboxInit());
   }
+#endif
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 
@@ -422,8 +428,6 @@ int UtilityMain(MainFunctionParams param
 #if !BUILDFLAG(IS_BSD)
   if (!sandbox::policy::IsUnsandboxedSandboxType(sandbox_type) &&
       (parameters.zygote_child || !pre_sandbox_hook.is_null())) {
-    sandbox_options.use_amd_specific_policies =
-        ShouldUseAmdGpuPolicy(sandbox_type);
     sandbox::policy::Sandbox::Initialize(
         sandbox_type, std::move(pre_sandbox_hook), sandbox_options);
   }
