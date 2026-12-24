$NetBSD$

Detect physical memory on NetBSD; otherwise the engine and GPU canvas
budgets fall back to assuming a fixed amount of RAM.

--- crates/engine-core/src/memory.rs.orig
+++ crates/engine-core/src/memory.rs
@@ -32,11 +32,16 @@
         let out = std::process::Command::new("/sbin/sysctl").args(["-n", "hw.physmem"]).output().ok()?;
         String::from_utf8(out.stdout).ok()?.trim().parse().ok()
     }
+    #[cfg(target_os = "netbsd")]
+    {
+        let out = std::process::Command::new("/sbin/sysctl").args(["-n", "hw.physmem64"]).output().ok()?;
+        String::from_utf8(out.stdout).ok()?.trim().parse().ok()
+    }
     #[cfg(windows)]
     {
         winsafe::GlobalMemoryStatusEx().map(|m| m.ullTotalPhys).ok().filter(|b| *b > 0)
     }
-    #[cfg(not(any(target_os = "macos", target_os = "linux", target_os = "freebsd", windows)))]
+    #[cfg(not(any(target_os = "macos", target_os = "linux", target_os = "freebsd", target_os = "netbsd", windows)))]
     {
         None
     }
