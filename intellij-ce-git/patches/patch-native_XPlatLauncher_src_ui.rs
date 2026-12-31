$NetBSD$

Make show_alert_impl print title and text to stderr on NetBSD instead of opening a GTK dialog.

--- native/XPlatLauncher/src/ui.rs
+++ native/XPlatLauncher/src/ui.rs
@@ -67,7 +67,12 @@
     };
 }
 
-#[cfg(not(any(target_os = "macos", target_os = "windows")))]
+#[cfg(target_os = "netbsd")]
+fn show_alert_impl(title: &str, text: &str) {
+    eprintln!("{title}\n{text}");
+}
+
+#[cfg(not(any(target_os = "macos", target_os = "windows", target_os = "netbsd")))]
 fn show_alert_impl(title: &str, text: &str) {
     use {
         log::error,
