$NetBSD$

1. ChromeBrowserPolicyConnector::EnablePlatformPolicySupport() does not exist
   in this Chromium version.  Remove the call block.

2. NetBSD: extend the resource_util::OverrideAssetPath() call site in the
   ChromeMainDelegateCef constructor from IS_LINUX to IS_LINUX||IS_BSD.  The
   definition of OverrideAssetPath() is already extended to IS_BSD by
   patch-zcef_cef_libcef_common_resource__util.cc, but without this hunk the
   call is never made on BSD: base::DIR_ASSETS keeps its default value (the
   directory of each executable) instead of the directory containing libcef.so.
   With it, CEF resources (resources.pak, chrome_*_percent.pak, locales/ and
   v8_context_snapshot.bin) resolve next to libcef.so in every process,
   exactly as on Linux.

--- cef/libcef/common/chrome/chrome_main_delegate_cef.cc.orig
+++ cef/libcef/common/chrome/chrome_main_delegate_cef.cc
@@ -147,7 +147,7 @@
       runner_(runner),
       settings_(settings),
       application_(application) {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   resource_util::OverrideAssetPath();
 #endif
 }
@@ -484,12 +484,6 @@
 
 std::optional<int> ChromeMainDelegateCef::PostEarlyInitialization(
     InvokedIn invoked_in) {
-  // Configure this before ChromeMainDelegate::PostEarlyInitialization
-  // triggers ChromeBrowserPolicyConnector creation.
-  if (settings_ && settings_->chrome_policy_id.length > 0) {
-    policy::ChromeBrowserPolicyConnector::EnablePlatformPolicySupport(
-        CefString(&settings_->chrome_policy_id).ToString());
-  }
 
   const auto result = ChromeMainDelegate::PostEarlyInitialization(invoked_in);
   if (!result) {