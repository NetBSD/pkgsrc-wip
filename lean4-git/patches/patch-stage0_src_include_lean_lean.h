$NetBSD$

Call compiler-provided alloca(). Fixes
Warning: reference to the libc supplied alloca(3); this most likely will not work. Please use the compiler provided version of alloca(3), by supplying the appropriate compiler flags (e.g. -std=gnu99).
https://github.com/leanprover/lean4/pull/14543

Use the compiler builtins for isnan()/signbit() in the fallback paths.  When
a source file includes <cmath> before this header, the later <math.h> is a
no-op and the unqualified C names are not declared in C++ on NetBSD.

--- stage0/src/include/lean/lean.h.orig
+++ stage0/src/include/lean/lean.h
@@ -54,7 +54,11 @@
 #include <stdnoreturn.h>
 #define LEAN_NORETURN _Noreturn
 #else
+#if defined(__GNUC__) || defined(__clang__)
+#define LEAN_ALLOCA(s) __builtin_alloca(s)
+#else
 #define LEAN_ALLOCA(s) alloca(s)
+#endif
 #define LEAN_NORETURN __attribute__((noreturn))
 #endif
 
@@ -3652,10 +3656,10 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b))
         return a + b;
     if (a == b)
-        return signbit(a) ? a : b;
+        return __builtin_signbit(a) ? a : b;
     return a < b ? a : b;
 #endif
 }
@@ -3671,14 +3675,14 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b)) {
-        if (isnan(a) && isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b)) {
+        if (__builtin_isnan(a) && __builtin_isnan(b))
             return a + b;
         (void)(a == b);
-        return isnan(a) ? b : a;
+        return __builtin_isnan(a) ? b : a;
     }
     if (a == b)
-        return signbit(a) ? a : b;
+        return __builtin_signbit(a) ? a : b;
     return a < b ? a : b;
 #endif
 }
@@ -3694,10 +3698,10 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b))
         return a + b;
     if (a == b)
-        return signbit(a) ? b : a;
+        return __builtin_signbit(a) ? b : a;
     return a > b ? a : b;
 #endif
 }
@@ -3713,14 +3717,14 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b)) {
-        if (isnan(a) && isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b)) {
+        if (__builtin_isnan(a) && __builtin_isnan(b))
             return a + b;
         (void)(a == b);
-        return isnan(a) ? b : a;
+        return __builtin_isnan(a) ? b : a;
     }
     if (a == b)
-        return signbit(a) ? b : a;
+        return __builtin_signbit(a) ? b : a;
     return a > b ? a : b;
 #endif
 }
@@ -3816,10 +3820,10 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b))
         return a + b;
     if (a == b)
-        return signbit(a) ? a : b;
+        return __builtin_signbit(a) ? a : b;
     return a < b ? a : b;
 #endif
 }
@@ -3835,14 +3839,14 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b)) {
-        if (isnan(a) && isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b)) {
+        if (__builtin_isnan(a) && __builtin_isnan(b))
             return a + b;
         (void)(a == b);
-        return isnan(a) ? b : a;
+        return __builtin_isnan(a) ? b : a;
     }
     if (a == b)
-        return signbit(a) ? a : b;
+        return __builtin_signbit(a) ? a : b;
     return a < b ? a : b;
 #endif
 }
@@ -3858,10 +3862,10 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b))
         return a + b;
     if (a == b)
-        return signbit(a) ? b : a;
+        return __builtin_signbit(a) ? b : a;
     return a > b ? a : b;
 #endif
 }
@@ -3877,14 +3881,14 @@
 #else
     // This is a fallback path taken if you build Lean using your system compiler and it does not
     // have the intrinsic above (i.e. your compiler is an older Clang or a different C compiler)
-    if (isnan(a) || isnan(b)) {
-        if (isnan(a) && isnan(b))
+    if (__builtin_isnan(a) || __builtin_isnan(b)) {
+        if (__builtin_isnan(a) && __builtin_isnan(b))
             return a + b;
         (void)(a == b);
-        return isnan(a) ? b : a;
+        return __builtin_isnan(a) ? b : a;
     }
     if (a == b)
-        return signbit(a) ? b : a;
+        return __builtin_signbit(a) ? b : a;
     return a > b ? a : b;
 #endif
 }
