$NetBSD$

Resolve the XDG config and cache directories on NetBSD, as on Linux.

--- native/XPlatLauncher/src/lib.rs
+++ native/XPlatLauncher/src/lib.rs
@@ -484,17 +484,17 @@
     Ok(get_user_home()?.join("Library/Caches"))
 }
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "netbsd"))]
 pub fn get_config_home() -> Result<PathBuf> {
     get_xdg_dir("XDG_CONFIG_HOME", ".config")
 }
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "netbsd"))]
 pub fn get_caches_home() -> Result<PathBuf> {
     get_xdg_dir("XDG_CACHE_HOME", ".cache")
 }
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "netbsd"))]
 fn get_xdg_dir(env_var_name: &str, fallback: &str) -> Result<PathBuf> {
     if let Ok(value) = env::var(env_var_name) {
         let path = PathBuf::from(value);
