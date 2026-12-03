$NetBSD: patch-src_main_java_com_google_devtools_build_lib_jni_JniLoader.java,v 1.4 2026/11/06 00:00:00 wiz Exp $

# Load the unix JNI library on NetBSD too by adding NETBSD to the OS switch in
# JniLoader (it must load main/native/libunix_jni.so).

--- src/main/java/com/google/devtools/build/lib/jni/JniLoader.java.orig
+++ src/main/java/com/google/devtools/build/lib/jni/JniLoader.java
@@ -39,6 +39,7 @@
       switch (OS.getCurrent()) {
         case LINUX:
         case FREEBSD:
+        case NETBSD:
         case OPENBSD:
         case UNKNOWN:
           loadLibrary("main/native/libunix_jni.so");
