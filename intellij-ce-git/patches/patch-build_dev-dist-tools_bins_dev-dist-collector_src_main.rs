$NetBSD$

Accept netbsd as the detected host OS and as a --os value in dev-dist-collector.

--- build/dev-dist-tools/bins/dev-dist-collector/src/main.rs
+++ build/dev-dist-tools/bins/dev-dist-collector/src/main.rs
@@ -259,13 +259,15 @@
         None => match std::env::consts::OS {
             "macos" => "mac",
             "linux" => "linux",
+            "netbsd" => "netbsd",
             "windows" => "windows",
-            host => bail!("unsupported host OS {host:?}, expected one of windows, macos, linux"),
+            host => bail!("unsupported host OS {host:?}, expected one of windows, macos, linux, netbsd"),
         },
         Some("macos") => "mac",
         Some("linux") => "linux",
+        Some("netbsd") => "netbsd",
         Some("windows") => "windows",
-        Some(other) => bail!("unknown --os value {other:?}, expected one of windows, macos, linux"),
+        Some(other) => bail!("unknown --os value {other:?}, expected one of windows, macos, linux, netbsd"),
     };
     Ok(os.to_owned())
 }
