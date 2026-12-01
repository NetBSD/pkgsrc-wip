$NetBSD$

https://github.com/LibRaw/LibRaw/issues/911

--- src/utils/read_utils.cpp.orig	2026-12-01 08:28:53.809206018 +0000
+++ src/utils/read_utils.cpp
@@ -17,7 +17,7 @@
  */
 
 #include "../../internal/dcraw_defs.h"
-#include <math.h>
+#include <cmath>
 
 #if defined(_MSC_VER) && (_MSC_VER <= 1600) 
 #include <float.h>
@@ -87,7 +87,7 @@ float libraw_int_to_float(int i)
     float f;
   } u;
   u.i = i;
-  if (isnan(u.f) || isinf(u.f))
+  if (std::isnan(u.f) || std::isinf(u.f))
 	  return 0.f;
   return u.f;
 }
@@ -126,7 +126,7 @@ double LibRaw::getreal(int type)
     rev = 7 * ((order == 0x4949) == (ntohs(0x1234) == 0x1234));
     for (i = 0; i < 8; i++)
       u.c[i ^ rev] = fgetc(ifp);
-    if (isnan(u.d) || isinf(u.d))
+    if (std::isnan(u.d) || std::isinf(u.d))
       return 0.f;
     return u.d;
   default:
