$NetBSD$

Set proper thread id on NetBSD.
https://github.com/leanprover/lean4/pull/14543

The clearenv()/environment handling moved to src/runtime/uv/process.cpp
(upstream commit 98caf1553e, which uses libuv), so no patch is needed for
that any more.

--- stage0/src/runtime/process.cpp.orig
+++ stage0/src/runtime/process.cpp
@@ -11,7 +11,7 @@
 #else
 #include <unistd.h>
 #include <limits.h> // NOLINT
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__NetBSD__)
 #include <pthread.h>
 #endif
 #endif
@@ -82,6 +82,8 @@
     uint64_t tid;
 #ifdef __APPLE__
     lean_always_assert(pthread_threadid_np(NULL, &tid) == 0);
+#elif defined(__NetBSD__)
+    tid = (uint64_t)pthread_self();
 #elif defined(LEAN_EMSCRIPTEN)
     tid = 0;
 #else
