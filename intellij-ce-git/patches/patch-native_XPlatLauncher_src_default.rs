$NetBSD$

Use the $IDE_HOME environment macro on NetBSD, as on Linux.

--- native/XPlatLauncher/src/default.rs
+++ native/XPlatLauncher/src/default.rs
@@ -23,7 +23,7 @@
 const IDE_HOME_MACRO: &str = "%IDE_HOME%";
 #[cfg(target_os = "macos")]
 const IDE_HOME_MACRO: &str = "$APP_PACKAGE/Contents";
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "netbsd"))]
 const IDE_HOME_MACRO: &str = "$IDE_HOME";
 
 #[cfg(target_os = "windows")]
