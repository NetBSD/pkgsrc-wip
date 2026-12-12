$NetBSD$

NetBSD same as macos


--- thirdparty/embree/common/sys/sysinfo.cpp
+++ thirdparty/embree/common/sys/sysinfo.cpp
@@ -672,7 +672,7 @@
     static int nThreads = -1;
     if (nThreads != -1) return nThreads;
 
-#if defined(__MACOSX__) || defined(__ANDROID__)
+#if defined(__MACOSX__) || defined(__ANDROID__) || defined(__NetBSD__)
     nThreads = sysconf(_SC_NPROCESSORS_ONLN); // does not work in Linux LXC container
     assert(nThreads);
 #elif defined(__EMSCRIPTEN__)
