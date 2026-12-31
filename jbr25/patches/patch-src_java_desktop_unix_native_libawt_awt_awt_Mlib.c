$NetBSD$

Resolve libmlib_image.so relative to the loaded libawt.so via dladdr(): the NetBSD runtime linker does not search the caller's DT_RPATH when resolving dlopen() names, so the bare JNI_LIB_NAME() lookup failed even though the library is installed next to it.

--- src/java.desktop/unix/native/libawt/awt/awt_Mlib.c.orig	2026-12-22 22:07:46.865927578 +0300
+++ src/java.desktop/unix/native/libawt/awt/awt_Mlib.c	2026-12-22 22:13:41.990667097 +0300
@@ -30,6 +30,8 @@
 #include <sys/types.h>
 #include <errno.h>
 #include <dlfcn.h>
+#include <libgen.h>
+#include <limits.h>
 #include "jni.h"
 #include <jni_util.h>
 #include "jvm_md.h"
@@ -99,7 +101,27 @@
     mlib_status ret = MLIB_SUCCESS;
     struct utsname name;
 
-    handle = dlopen(JNI_LIB_NAME("mlib_image"), RTLD_LAZY);
+    /* The NetBSD runtime linker does not search the DT_RPATH of the calling
+     * object when resolving a dlopen() name, and the JBR lib directory is
+     * not part of the system search path, so the bare JNI_LIB_NAME() lookup
+     * fails even though libmlib_image.so is installed next to this library.
+     * Find the directory of the loaded object with dladdr() and load from
+     * there, falling back to the bare name. */
+    {
+        Dl_info mlib_dlinfo;
+        char mlib_dir[PATH_MAX];
+        char mlib_path[PATH_MAX];
+
+        if (dladdr((const void *)&s_timeIt, &mlib_dlinfo) != 0 &&
+            mlib_dlinfo.dli_fname != NULL) {
+            snprintf(mlib_dir, sizeof(mlib_dir), "%s", mlib_dlinfo.dli_fname);
+            snprintf(mlib_path, sizeof(mlib_path), "%s/%s",
+                     dirname(mlib_dir), JNI_LIB_NAME("mlib_image"));
+            handle = dlopen(mlib_path, RTLD_LAZY);
+        } else {
+            handle = dlopen(JNI_LIB_NAME("mlib_image"), RTLD_LAZY);
+        }
+    }
 
     if (handle == NULL) {
         if (s_timeIt || s_verbose) {
