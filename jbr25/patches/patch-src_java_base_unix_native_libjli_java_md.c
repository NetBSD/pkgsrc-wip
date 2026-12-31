$NetBSD$

Clear LD_LIBRARY_PATH when running setuid/setgid on BSD (issetugid), as
jdk25u does; the FreeBSD sysctl/procctl hunks are inactive (jdk25u).

--- src/java.base/unix/native/libjli/java_md.c.orig	2026-12-22 08:37:35.837413840 +0300
+++ src/java.base/unix/native/libjli/java_md.c	2026-12-22 08:37:35.841193512 +0300
@@ -36,6 +36,16 @@
 #include <sys/stat.h>
 #include <unistd.h>
 #include <sys/types.h>
+#ifdef __FreeBSD__
+#include <sys/sysctl.h>
+#include <sys/procctl.h>
+#ifndef PROC_STACKGAP_DISABLE
+#define PROC_STACKGAP_DISABLE	0x0002
+#endif
+#ifndef PROC_STACKGAP_CTL
+#define PROC_STACKGAP_CTL	17
+#endif
+#endif /* __FreeBSD__ */
 #include "manifest_info.h"
 
 
@@ -297,6 +307,16 @@
     }
 #endif /* __linux */
 
+#ifdef _BSDONLY_SOURCE
+    /*
+     * The BSD's (except MacOSX which doesn't include this file), also clear
+     * LD_LIBRARY_PATH when a binary is running setuid or setgid.
+     */
+    if (issetugid()) {
+     return JNI_FALSE;
+    }
+#endif /* _BSDONLY_SOURCE */
+
     /*
      * Prevent recursions. Since LD_LIBRARY_PATH is the one which will be set by
      * previous versions of the JDK, thus it is the only path that matters here.
@@ -615,8 +635,9 @@
  * onwards the filename returned in DL_info structure from dladdr is
  * an absolute pathname so technically realpath isn't required.
  * On Linux we read the executable name from /proc/self/exe.
- * As a fallback, and for platforms other than Solaris and Linux,
- * we use FindExecName to compute the executable name.
+ * On FreeBSD, we get the executable name via sysctl(3).
+ * As a fallback, and for platforms other than Solaris, Linux, and
+ * FreeBSD we use FindExecName to compute the executable name.
  */
 const char*
 SetExecname(char **argv)
@@ -632,7 +653,17 @@
             exec_path = JLI_StringDup(buf);
         }
     }
-#else /* !__linux__ */
+#elif defined(__FreeBSD__)
+    {
+        char buf[PATH_MAX+1];
+        int name[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1 };
+        size_t len = sizeof(buf);
+        if (sysctl(name, 4, buf, &len, NULL, 0) == 0 && len > 0) {
+            buf[len] = '\0';
+            exec_path = JLI_StringDup(buf);
+        }
+    }
+#else /* !__linux__ && !__FreeBSD__ */
     {
         /* Not implemented */
     }
@@ -799,6 +830,18 @@
     AddOption(toolkit_option, NULL);
 #endif // __linux
 
+#ifdef __FreeBSD__
+    /*
+     * Kernel stack guard pages interfere with the JVM's guard pages on the
+     * thread stacks and prevent correct stack overflow detection and the
+     * use of reserved pages to allow critical sections to complete.
+     *
+     * Attempt to disable the kernel stack guard pages here before any threads
+     * are created.
+     */
+    int arg = PROC_STACKGAP_DISABLE;
+    procctl(P_PID, getpid(), PROC_STACKGAP_CTL, &arg);
+#endif
     ShowSplashScreen();
     return ContinueInNewThread(ifn, threadStackSize, argc, argv, mode, what, ret);
 }
