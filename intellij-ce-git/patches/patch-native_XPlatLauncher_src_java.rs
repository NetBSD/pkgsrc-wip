$NetBSD$

Point the NetBSD launcher JVM library at lib/server/libjvm.so, as on Linux.

--- native/XPlatLauncher/src/java.rs
+++ native/XPlatLauncher/src/java.rs
@@ -33,6 +33,8 @@
 const JVM_LIB_REL_PATH: &str = "lib/libjli.dylib";
 #[cfg(target_os = "linux")]
 const JVM_LIB_REL_PATH: &str = "lib/server/libjvm.so";
+#[cfg(target_os = "netbsd")]
+const JVM_LIB_REL_PATH: &str = "lib/server/libjvm.so";
 
 static DEBUG_MODE: AtomicBool = AtomicBool::new(true);
 static HOOK_MESSAGES: Mutex<Option<Vec<String>>> = Mutex::new(None);
