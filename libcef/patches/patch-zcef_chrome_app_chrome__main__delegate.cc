$NetBSD$

CEF reconciling patch: CEF changes on top of NetBSD-patched tree.
Also fixes API mismatches with this Chromium version:
- CleanupOnUIThread() is not declared in the header, so don't add it
- MemorySystem is a value member (not unique_ptr), so don't make_unique
- GetResourceBundleDelegate() doesn't exist, use nullptr instead

--- chrome/app/chrome_main_delegate.cc.orig
+++ chrome/app/chrome_main_delegate.cc
@@ -38,6 +38,7 @@
 #include "base/time/time.h"
 #include "base/timer/timer.h"
 #include "build/build_config.h"
+#include "cef/libcef/features/features.h"
 #include "chrome/browser/buildflags.h"
 #include "chrome/browser/chrome_content_browser_client.h"
 #include "chrome/browser/chrome_resource_bundle_helper.h"
@@ -534,6 +535,7 @@
   int (*function)(content::MainFunctionParams);
 };

+#if !BUILDFLAG(ENABLE_CEF)
 // Initializes the user data dir. Must be called before InitializeLocalState().
 void InitializeUserDataDir(base::CommandLine* command_line) {
 #if BUILDFLAG(IS_WIN)
@@ -621,6 +623,7 @@

 #endif  // BUILDFLAG(IS_WIN)
 }
+#endif  // !BUILDFLAG(ENABLE_CEF)

 #if !BUILDFLAG(IS_ANDROID)
 void InitLogging(const std::string& process_type) {
@@ -770,7 +773,7 @@
     // future session's metrics.
     DeferBrowserMetrics(user_data_dir);

-#if BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_WIN) && !BUILDFLAG(ENABLE_CEF)
     // In the case the process is not the singleton process, the uninstall tasks
     // need to be executed here. A window will be displayed asking to close all
     // running instances.
@@ -849,7 +852,7 @@

   // Initializes the resource bundle and determines the locale.
   std::string actual_locale = LoadLocalState(
-      chrome_feature_list_creator, invoked_in_browser->is_running_test);
+      chrome_feature_list_creator, nullptr, invoked_in_browser->is_running_test);
   chrome_feature_list_creator->SetApplicationLocale(actual_locale);

 #if BUILDFLAG(CHROME_FOR_TESTING)
@@ -872,6 +875,8 @@
       new net::NetworkChangeNotifierFactoryAndroid());
 #endif

+#if !BUILDFLAG(ENABLE_CEF)
+  // Avoid CEF crash with multi-threaded-message-loop.
   bool record = true;
 #if BUILDFLAG(IS_ANDROID)
   record =
@@ -880,6 +885,7 @@
   if (record) {
     chrome_content_browser_client_->startup_data()->RecordCoreSystemProfile();
   }
+#endif  // !BUILDFLAG(ENABLE_CEF)

 #if BUILDFLAG(IS_ANDROID)
   UmaSessionStats::OnStartup();
@@ -944,8 +950,8 @@
       std::make_unique<ChromeThreadProfilerClient>());

 // `ChromeMainDelegateAndroid::PreSandboxStartup` creates the profiler a little
-// later.
-#if !BUILDFLAG(IS_ANDROID)
+// later. Same with CEF.
+#if !BUILDFLAG(IS_ANDROID) && !BUILDFLAG(ENABLE_CEF)
   // Start the sampling profiler as early as possible - namely, once the thread
   // pool has been created.
   sampling_profiler_ = std::make_unique<MainThreadStackSamplingProfiler>();
@@ -1335,6 +1341,7 @@
   std::string process_type =
       command_line.GetSwitchValueASCII(switches::kProcessType);

+#if !BUILDFLAG(ENABLE_CEF)
   crash_reporter::InitializeCrashKeys();

 #if BUILDFLAG(IS_POSIX)
@@ -1350,6 +1357,7 @@
   if (chrome::ProcessNeedsProfileDir(process_type)) {
     InitializeUserDataDir(base::CommandLine::ForCurrentProcess());
   }
+#endif  // !BUILDFLAG(ENABLE_CEF)

   // Register component_updater PathProvider after DIR_USER_DATA overridden by
   // command line flags. Maybe move the chrome PathProvider down here also?
@@ -1448,7 +1456,7 @@
 #else
     const std::string loaded_locale =
         ui::ResourceBundle::InitSharedInstanceWithLocale(
-            locale, nullptr, ui::ResourceBundle::LOAD_COMMON_RESOURCES);
+            locale, nullptr, ui::ResourceBundle::LOAD_COMMON_RESOURCES);

     base::FilePath resources_pack_path;
     base::PathService::Get(chrome::FILE_RESOURCES_PACK, &resources_pack_path);
@@ -1458,6 +1466,7 @@
     CHECK(!loaded_locale.empty()) << "Locale could not be found for " << locale;
   }

+#if !BUILDFLAG(ENABLE_CEF)
 #if BUILDFLAG(IS_POSIX) && !BUILDFLAG(IS_MAC) && !BUILDFLAG(IS_BSD)
   // Zygote needs to call InitCrashReporter() in RunZygote().
   if (process_type != switches::kZygoteProcess &&
@@ -1494,6 +1503,7 @@
   // After all the platform Breakpads have been initialized, store the command
   // line for crash reporting.
   crash_keys::SetCrashKeysFromCommandLine(command_line);
+#endif  // !BUILDFLAG(ENABLE_CEF)

 #if BUILDFLAG(ENABLE_PDF)
   MaybePatchGdiGetFontData();
@@ -1614,6 +1624,7 @@
     SetUpProfilingShutdownHandler();
   }

+#if !BUILDFLAG(ENABLE_CEF)
   // Needs to be called after we have chrome::DIR_USER_DATA.  BrowserMain sets
   // this up for the browser process in a different manner.
   const base::CommandLine* command_line =
@@ -1626,6 +1637,7 @@

   // Reset the command line for the newly spawned process.
   crash_keys::SetCrashKeysFromCommandLine(*command_line);
+#endif  // !BUILDFLAG(ENABLE_CEF)
 }

 #endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
