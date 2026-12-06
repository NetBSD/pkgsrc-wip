$NetBSD$

include C style, this is also included from C files


--- platform/linuxbsd/platform_config.h
+++ platform/linuxbsd/platform_config.h
@@ -35,7 +35,7 @@
 #endif
 
 #if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
-#include <cstdlib> // alloca
+#include <stdlib.h> // alloca
 // FreeBSD and OpenBSD use pthread_set_name_np, while other platforms,
 // include NetBSD, use pthread_setname_np. NetBSD's version however requires
 // a different format, we handle this directly in thread_posix.
