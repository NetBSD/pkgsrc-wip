$NetBSD$

NetBSD (like all *BSD) has no alloca.h; alloca() is declared in
stdlib.h, which is included just below.  Guard the include with
_ALLBSD_SOURCE -- the same idiom JBR already uses in
src/java.base/unix/native/libjava/path_util.c.

--- src/hotspot/share/utilities/globalDefinitions_gcc.hpp.orig
+++ src/hotspot/share/utilities/globalDefinitions_gcc.hpp
@@ -31,7 +31,9 @@
 // globally used constants & types, class (forward)
 // declarations and a few frequently used utility functions.
 
+#if !defined(_ALLBSD_SOURCE)
 #include <alloca.h>
+#endif
 #include <ctype.h>
 #include <inttypes.h>
 #include <string.h>
