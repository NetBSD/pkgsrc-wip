$NetBSD$

ChromeBrowserPolicyConnector::EnablePlatformPolicySupport() does not exist
in this Chromium version. Remove the call block.

--- cef/libcef/common/chrome/chrome_main_delegate_cef.cc.orig
+++ cef/libcef/common/chrome/chrome_main_delegate_cef.cc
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
