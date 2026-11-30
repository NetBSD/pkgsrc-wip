$NetBSD$

https://github.com/LibRaw/LibRaw/issues/911

--- src/utils/read_utils.cpp.orig	2026-10-24 09:24:46.000000000 +0000
+++ src/utils/read_utils.cpp
@@ -17,12 +17,20 @@
  */
 
 #include "../../internal/dcraw_defs.h"
-#include <math.h>
-
-#if defined(_MSC_VER) && (_MSC_VER <= 1600) 
-#include <float.h>
-#define isnan(a) _isnan(a)
-#define isinf(x) (!_finite(x) && !_isnan(x))
+#if defined(__cplusplus)
+  #include <cmath>
+  #define __libraw_isinf(x)  std::isinf(x)
+  #define __libraw_isnan(x)  std::isnan(x)
+#else
+  #include <math.h>
+  #if defined(_MSC_VER) && (_MSC_VER <= 1600) 
+    #include <float.h>
+    #define __libraw_isinf(x) (!_finite(x) && !_isnan(x))
+    #define __libraw_isnan(a) _isnan(a)
+  #else
+    #define __libraw_isinf(x)  isinf(x)
+    #define __libraw_isnan(x)  isnan(x)
+  #endif
 #endif
 
 
@@ -87,7 +95,7 @@ float libraw_int_to_float(int i)
     float f;
   } u;
   u.i = i;
-  if (isnan(u.f) || isinf(u.f))
+  if (__libraw_isnan(u.f) || __libraw_isinf(u.f))
 	  return 0.f;
   return u.f;
 }
@@ -126,7 +134,7 @@ double LibRaw::getreal(int type)
     rev = 7 * ((order == 0x4949) == (ntohs(0x1234) == 0x1234));
     for (i = 0; i < 8; i++)
       u.c[i ^ rev] = fgetc(ifp);
-    if (isnan(u.d) || isinf(u.d))
+    if (__libraw_isnan(u.d) || __libraw_isinf(u.d))
       return 0.f;
     return u.d;
   default:
