$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- content/utility/on_device_model/on_device_model_sandbox_init.cc.orig	2026-12-22 18:37:26.883402160 +0000
+++ content/utility/on_device_model/on_device_model_sandbox_init.cc
@@ -19,10 +19,20 @@
 #endif
 
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
+#include <dlfcn.h>
 #include <errno.h>
+#include <sys/stat.h>
+#if BUILDFLAG(IS_BSD)
+#include <sys/types.h>
+#else
+#include <sys/sysmacros.h>
+#endif
 
+#include "base/files/file_enumerator.h"
+#include "base/strings/stringprintf.h"
 #include "content/common/gpu_pre_sandbox_hook_linux.h"
 #include "gpu/config/gpu_info_collector.h"  // nogncheck
+#include "sandbox/policy/features.h"
 #if BUILDFLAG(IS_BSD)
 #include "sandbox/policy/sandbox.h"
 #else
@@ -184,11 +194,27 @@ bool PreSandboxInit() {
         }
       }
     }
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+    // Pin the Vulkan loader selected by Dawn. Must run while `instance` is in
+    // scope: it holds the loader via VulkanInstance::mVulkanLib, dlopen()ed
+    // with RTLD_NOW and dlclose()d on destruction
+    // (third_party/dawn/src/dawn/common/DynamicLib.cpp). RTLD_NOLOAD finds it
+    // by SONAME without loading anything; RTLD_NODELETE keeps it loaded after
+    // `instance` is destroyed, so later dlopen("libvulkan.so.1") calls (e.g.
+    // content::LoadLibrariesForGpu()) reuse it instead of loading another copy.
+    dlopen("libvulkan.so.1", RTLD_NOW | RTLD_NOLOAD | RTLD_NODELETE);
+#elif BUILDFLAG(IS_BSD)
+    dlopen("libvulkan.so", RTLD_NOW | RTLD_NOLOAD | RTLD_NODELETE);
+#endif
 #endif
   }
   return true;
 }
 
+bool WasPreSandboxInitCalled() {
+  return g_pre_sandbox_init_called;
+}
+
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 void AddSandboxLinuxOptions(sandbox::policy::SandboxLinux::Options& options) {
   // Make sure any necessary vendor-specific options are set.
@@ -204,24 +230,43 @@ void AddSandboxLinuxOptions(sandbox::pol
   // is only needed for the chroot layer.
   options.check_for_open_directories = false;
 
+#if !BUILDFLAG(IS_BSD)
   if (base::FeatureList::IsEnabled(
           sandbox::policy::features::
               kOnDeviceModelExecutionMultiThreadedSandbox)) {
     // Allow threads during sandbox init. Seccomp-BPF will be applied via TSYNC.
     options.allow_threads_during_sandbox_init = true;
   }
+#endif
 }
 
-bool PreSandboxHook(sandbox::policy::SandboxLinux::Options options) {
+bool PreSandboxHook(bool run_pre_sandbox_init,
+                    sandbox::policy::SandboxLinux::Options options) {
 #if !BUILDFLAG(IS_BSD)
   std::vector<sandbox::syscall_broker::BrokerFilePermission> file_permissions =
       content::FilePermissionsForGpu(options);
   file_permissions.push_back(
       sandbox::syscall_broker::BrokerFilePermission::ReadOnly(
           "/sys/devices/system/cpu/online"));
+      AddVulkanDriverPermissions(file_permissions);
 
   sandbox::policy::SandboxLinux::GetInstance()->StartBrokerProcess(
       content::CommandSetForGPU(options), file_permissions, options);
+
+  if (run_pre_sandbox_init) {
+    // Now that the broker process has been forked from a single-threaded
+    // process, warm drivers and load internal libraries. Any threads spawned
+    // here will be synchronized and covered when StartSeccompBPF() applies the
+    // Seccomp-BPF filter via TSYNC immediately following this hook.
+    //
+    // Must run before content::LoadLibrariesForGpu(), whose
+    // dlopen("libvulkan.so.1") would otherwise load a loader other than Dawn's
+    // (e.g. the system one in non-component builds). Dawn would then load
+    // "<module_dir>/libvulkan.so.1" as a second copy.
+    if (!PreSandboxInit()) {
+      return false;
+    }
+  }
 #endif
 
   if (!content::LoadLibrariesForGpu(options)) {
