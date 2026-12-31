$NetBSD$

Render the NetBSD product files: OS name "NetBSD", keep the X11 and GTK lines like Linux does, and give the launcher a Linux-style runtime path (the launcher finds the system JBR itself).

--- build/dev-dist-tools/bins/product-files/src/render.rs
+++ build/dev-dist-tools/bins/product-files/src/render.rs
@@ -9,9 +9,11 @@
     VmOptions,
 };
 
-// OS names are `OsFamily.osName`, and architecture names are `JvmArchitecture.dirName`.
+// OS names are `OsFamily.osName`, and architecture names are `JvmArchitecture.dirName`. NetBSD has no production
+// `OsFamily`; the pkgsrc package of the IDE names its family after the platform.
 pub(crate) const OS_MAC: &str = "macOS";
 pub(crate) const OS_LINUX: &str = "Linux";
+pub(crate) const OS_NETBSD: &str = "NetBSD";
 pub(crate) const OS_WINDOWS: &str = "Windows";
 
 /// One `HOST_PLATFORMS` entry: the OS and the architecture that a distribution is for.
@@ -26,6 +28,7 @@
     let os = match os_token {
         "darwin" => Some(OS_MAC),
         "linux" => Some(OS_LINUX),
+        "netbsd" => Some(OS_NETBSD),
         "windows" => Some(OS_WINDOWS),
         _ => None,
     };
@@ -214,7 +217,8 @@
     if os != OS_MAC {
         exclusions.extend(["/sun.lwawt", "/com.apple"]);
     }
-    if os != OS_LINUX {
+    // NetBSD runs the X11 and the GTK packages like Linux does, so it keeps their lines.
+    if os != OS_LINUX && os != OS_NETBSD {
         exclusions.extend(["/sun.awt.X11", "/com.sun.java.swing.plaf.gtk"]);
     }
     let mut result = Vec::new();
@@ -397,6 +401,9 @@
             )
         }
         OS_LINUX => (format!("bin/{}", model.base_file_name), "jbr/bin/java".to_owned()),
+        // The launcher reads neither path; a NetBSD home bundles no runtime and the launcher finds the system JBR
+        // of the pkgsrc package itself. The Linux spelling keeps the file consistent with the other Unix rows.
+        OS_NETBSD => (format!("bin/{}", model.base_file_name), "jbr/bin/java".to_owned()),
         _ => (
             format!("bin/{}.exe", add_64_if_needed(&model.base_file_name, model.language_server)),
             "jbr/bin/java.exe".to_owned(),
@@ -541,7 +548,7 @@
     match os {
         OS_MAC if language_server => format!("bin/{base_file_name}.vmoptions"),
         OS_MAC => format!("../bin/{base_file_name}.vmoptions"),
-        OS_LINUX => format!("bin/{}.vmoptions", add_64_if_needed(base_file_name, language_server)),
+        OS_LINUX | OS_NETBSD => format!("bin/{}.vmoptions", add_64_if_needed(base_file_name, language_server)),
         _ => format!("bin/{}.exe.vmoptions", add_64_if_needed(base_file_name, language_server)),
     }
 }
