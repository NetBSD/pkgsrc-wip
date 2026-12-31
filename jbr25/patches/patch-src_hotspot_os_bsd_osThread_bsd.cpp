$NetBSD$

thread_id_t is pid_t (int) on *BSD, so initialize it with 0
instead of nullptr (nullptr only works for the macOS thread_t).

--- src/hotspot/os/bsd/osThread_bsd.cpp.orig	2026-12-15 12:21:08.436400472 +0300
+++ src/hotspot/os/bsd/osThread_bsd.cpp	2026-12-15 12:22:18.059458557 +0300
@@ -30,7 +30,9 @@
 
 OSThread::OSThread()
   : _thread_id(
-#ifdef __APPLE__
+        // thread_id_t is an integer type on all *BSD, so nullptr
+        // cannot be used to initialize it there.
+#ifdef _ALLBSD_SOURCE
         0
 #else
         nullptr
