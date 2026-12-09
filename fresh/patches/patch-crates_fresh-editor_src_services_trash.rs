$NetBSD$

Do not use the system trash when deleting from the file explorer on NetBSD.

NetBSD has no system-wide trash facility, so the trash crate cannot honour
trash::delete() there and the editor aborts instead of reporting a plain
error to the user.  On NetBSD, move the file to the editor's own trash
directory (~/.local/share/fresh/trash/) directly; on every other platform,
keep using the system trash and fall back to that directory only when
trash::delete() fails.

Not yet submitted upstream.

--- crates/fresh-editor/src/services/trash.rs.orig
+++ crates/fresh-editor/src/services/trash.rs
@@ -16,7 +16,30 @@
     if fs.remote_connection_info().is_some() {
         move_to_remote_trash(fs, path)
     } else {
-        trash::delete(path).map_err(std::io::Error::other)
+        try_system_trash_or_local(fs, path)
+    }
+}
+
+/// Try the system trash, falling back to the local trash directory on failure.
+/// On platforms where the `trash` crate is known to be unreliable (e.g. NetBSD),
+/// skip the system trash attempt entirely.
+#[cfg(target_os = "netbsd")]
+fn try_system_trash_or_local(fs: &dyn FileSystem, path: &Path) -> std::io::Result<()> {
+    tracing::info!("NetBSD detected - skipping system trash, using local trash directory instead.");
+    move_to_remote_trash(fs, path)
+}
+
+#[cfg(not(target_os = "netbsd"))]
+fn try_system_trash_or_local(fs: &dyn FileSystem, path: &Path) -> std::io::Result<()> {
+    match trash::delete(path) {
+        Ok(()) => Ok(()),
+        Err(e) => {
+            tracing::warn!(
+                "System trash failed for {:?}: {}. Falling back to local trash directory.",
+                path, e
+            );
+            move_to_remote_trash(fs, path)
+        }
     }
 }
 
