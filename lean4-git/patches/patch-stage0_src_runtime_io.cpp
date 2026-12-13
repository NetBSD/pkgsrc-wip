$NetBSD$

NetBSD has no <linux/fs.h> and no renameat2/RENAME_NOREPLACE.  Implement
lean_io_rename_if_new without them: link()/unlink() gives the atomic
no-clobber rename for non-directories, and directories fall back to an
lstat() existence check followed by rename().

--- stage0/src/runtime/io.cpp.orig
+++ stage0/src/runtime/io.cpp
@@ -61,7 +61,9 @@
 #ifndef LEAN_WINDOWS
 #ifndef __APPLE__
 #include <sys/syscall.h>
+#ifndef __NetBSD__
 #include <linux/fs.h> // RENAME_NOREPLACE
+#endif
 #endif
 #endif
 
@@ -1285,6 +1287,28 @@
 #else
 #if defined(__APPLE__)
     bool ok = renameatx_np(AT_FDCWD, from_str, AT_FDCWD, to_str, RENAME_EXCL) == 0;
+#elif defined(__NetBSD__)
+    // NetBSD has no renameat2/RENAME_NOREPLACE.  link() fails with EEXIST when
+    // the destination exists, which gives the no-clobber guarantee for files;
+    // directories cannot be hard-linked, so check and then rename() them.
+    struct stat from_st;
+    bool ok = false;
+    if (lstat(from_str, &from_st) == 0 && S_ISDIR(from_st.st_mode)) {
+        struct stat to_st;
+        if (lstat(to_str, &to_st) == 0) {
+            errno = EEXIST;
+        } else {
+            ok = std::rename(from_str, to_str) == 0;
+        }
+    } else {
+        ok = link(from_str, to_str) == 0;
+        if (ok && unlink(from_str) != 0) {
+            int saved = errno;
+            unlink(to_str);
+            errno = saved;
+            ok = false;
+        }
+    }
 #else
     // glibc 2.26 does not yet have `renameat2` (2.28+)
     bool ok = syscall(SYS_renameat2, AT_FDCWD, from_str, AT_FDCWD, to_str, RENAME_NOREPLACE) == 0;
