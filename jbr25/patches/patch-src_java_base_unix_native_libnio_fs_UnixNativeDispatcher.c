$NetBSD$

NetBSD/FreeBSD use extattr_*() for file xattrs (their sys/xattr.h
fgetxattr is Linux-style with different arity than the macOS 6-arg
calls); fix ssize_t result handling (jdk25u).

--- src/java.base/unix/native/libnio/fs/UnixNativeDispatcher.c.orig	2026-12-22 08:37:35.877087824 +0300
+++ src/java.base/unix/native/libnio/fs/UnixNativeDispatcher.c	2026-12-22 08:37:35.880694389 +0300
@@ -42,8 +42,10 @@
 #endif
 #include <sys/time.h>
 
-#if defined(__linux__) || defined(_ALLBSD_SOURCE)
+#if defined(__linux__) || defined(MACOSX)
 #include <sys/xattr.h>
+#elif defined(__FreeBSD__) || defined(__NetBSD__)
+#include <sys/extattr.h>
 #endif
 
 #if defined(_AIX)
@@ -182,7 +184,7 @@
 static jfieldID attrs_st_ctime_sec;
 static jfieldID attrs_st_ctime_nsec;
 
-#if defined(_DARWIN_FEATURE_64_BIT_INODE) || defined(__linux__)
+#if defined(_DARWIN_FEATURE_64_BIT_INODE) || defined(__linux__) || defined(__FreeBSD__)
 static jfieldID attrs_st_birthtime_sec;
 #endif
 #if defined(__linux__) // Linux has nsec granularity if supported
@@ -306,7 +308,7 @@
     attrs_st_ctime_nsec = (*env)->GetFieldID(env, clazz, "st_ctime_nsec", "J");
     CHECK_NULL_RETURN(attrs_st_ctime_nsec, 0);
 
-#if defined(_DARWIN_FEATURE_64_BIT_INODE) || defined(__linux__)
+#if defined(_DARWIN_FEATURE_64_BIT_INODE) || defined(__linux__) || defined(__FreeBSD__)
     attrs_st_birthtime_sec = (*env)->GetFieldID(env, clazz, "st_birthtime_sec", "J");
     CHECK_NULL_RETURN(attrs_st_birthtime_sec, 0);
 #endif
@@ -378,7 +380,7 @@
 
     /* supports file birthtime */
 
-#ifdef _DARWIN_FEATURE_64_BIT_INODE
+#if defined(_DARWIN_FEATURE_64_BIT_INODE) || defined(__FreeBSD__)
     capabilities |= sun_nio_fs_UnixNativeDispatcher_SUPPORTS_BIRTHTIME;
 #endif
 #if defined(__linux__)
@@ -627,7 +629,7 @@
     (*env)->SetLongField(env, attrs, attrs_st_mtime_sec, (jlong)buf->st_mtime);
     (*env)->SetLongField(env, attrs, attrs_st_ctime_sec, (jlong)buf->st_ctime);
 
-#ifdef _DARWIN_FEATURE_64_BIT_INODE
+#if defined(_DARWIN_FEATURE_64_BIT_INODE) || defined(__FreeBSD__)
     // birthtime_available defaults to 'false'; on Darwin, it is always true
     (*env)->SetLongField(env, attrs, attrs_st_birthtime_sec, (jlong)buf->st_birthtime);
     (*env)->SetBooleanField(env, attrs, attrs_birthtime_available, (jboolean)JNI_TRUE);
@@ -1399,21 +1401,23 @@
 Java_sun_nio_fs_UnixNativeDispatcher_fgetxattr0(JNIEnv* env, jclass clazz,
     jint fd, jlong nameAddress, jlong valueAddress, jint valueLen)
 {
-    size_t res = -1;
+    ssize_t res = -1;
     const char* name = jlong_to_ptr(nameAddress);
     void* value = jlong_to_ptr(valueAddress);
 
 #ifdef __linux__
     res = fgetxattr(fd, name, value, valueLen);
-#elif defined(_ALLBSD_SOURCE)
+#elif defined(MACOSX)
     res = fgetxattr(fd, name, value, valueLen, 0, 0);
+#elif defined(__FreeBSD__) || defined(__NetBSD__)
+    res = extattr_get_fd(fd, EXTATTR_NAMESPACE_USER, name, value, (size_t)valueLen);
 #elif defined(_AIX)
     res = fgetea(fd, name, value, valueLen);
 #else
     throwUnixException(env, ENOTSUP);
 #endif
 
-    if (res == (size_t)-1)
+    if (res == (ssize_t)-1)
         throwUnixException(env, errno);
     return (jint)res;
 }
@@ -1428,8 +1432,10 @@
 
 #ifdef __linux__
     res = fsetxattr(fd, name, value, valueLen, 0);
-#elif defined(_ALLBSD_SOURCE)
+#elif defined(MACOSX)
     res = fsetxattr(fd, name, value, valueLen, 0, 0);
+#elif defined(__FreeBSD__) || defined(__NetBSD__)
+    res = extattr_set_fd(fd, EXTATTR_NAMESPACE_USER, name, value, (size_t)valueLen);
 #elif defined(_AIX)
     res = fsetea(fd, name, value, valueLen, 0);
 #else
@@ -1449,8 +1455,10 @@
 
 #ifdef __linux__
     res = fremovexattr(fd, name);
-#elif defined(_ALLBSD_SOURCE)
+#elif defined(MACOSX)
     res = fremovexattr(fd, name, 0);
+#elif defined(__FreeBSD__) || defined(__NetBSD__)
+    res = extattr_delete_fd(fd, EXTATTR_NAMESPACE_USER, name);
 #elif defined(_AIX)
     res = fremoveea(fd, name);
 #else
@@ -1465,20 +1473,22 @@
 Java_sun_nio_fs_UnixNativeDispatcher_flistxattr(JNIEnv* env, jclass clazz,
     jint fd, jlong listAddress, jint size)
 {
-    size_t res = -1;
+    ssize_t res = -1;
     char* list = jlong_to_ptr(listAddress);
 
 #ifdef __linux__
     res = flistxattr(fd, list, (size_t)size);
-#elif defined(_ALLBSD_SOURCE)
+#elif defined(MACOSX)
     res = flistxattr(fd, list, (size_t)size, 0);
+#elif defined(__FreeBSD__) || defined(__NetBSD__)
+    res = extattr_list_fd(fd, EXTATTR_NAMESPACE_USER, list, (size_t)size);
 #elif defined(_AIX)
     res = flistea(fd, list, (size_t)size);
 #else
     throwUnixException(env, ENOTSUP);
 #endif
 
-    if (res == (size_t)-1)
+    if (res == (ssize_t)-1)
         throwUnixException(env, errno);
     return (jint)res;
 }
