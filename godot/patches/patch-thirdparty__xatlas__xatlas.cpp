$NetBSD$

Include <stdlib.h> in xatlas for malloc().

--- thirdparty/xatlas/xatlas.cpp
+++ thirdparty/xatlas/xatlas.cpp
@@ -52,6 +52,7 @@
 #include <stdint.h>
 #include <stdio.h>
 #include <string.h>
+#include <stdlib.h>
 
 #ifndef XA_DEBUG
 #ifdef NDEBUG
