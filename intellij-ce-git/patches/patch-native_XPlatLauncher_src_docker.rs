$NetBSD$

Make is_running_in_docker() return false on NetBSD (no control group inspection).

--- native/XPlatLauncher/src/docker.rs
+++ native/XPlatLauncher/src/docker.rs
@@ -37,6 +37,11 @@
     Ok(false)
 }
 
+#[cfg(target_os = "netbsd")]
+pub fn is_running_in_docker() -> Result<bool> {
+    Ok(false)
+}
+
 /**
  * Docker environment set control groups with a special names that include docker as a suffix.
  * Check Linux control groups and look over file content for Docker or lxc.
