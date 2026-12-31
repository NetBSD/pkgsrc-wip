$NetBSD$

Use closefrom() for _BSDONLY_SOURCE instead of the /proc-based descriptor
scan (opendir/readdir are not fork-safe), and restore the default SIGPIPE
disposition in the exec child (jdk25u).

--- src/java.base/unix/native/libjava/childproc.c.orig	2026-12-22 08:37:35.778387334 +0300
+++ src/java.base/unix/native/libjava/childproc.c	2026-12-22 08:37:35.781933965 +0300
@@ -52,6 +52,32 @@
     return (fd == -1) ? 0 : close(fd);
 }
 
+#if defined(_BSDONLY_SOURCE)
+/*
+ * Quoting POSIX: "If a multi-threaded process calls fork(), the new
+ * process shall contain a replica of the calling thread and its entire
+ * address space, possibly including the states of mutexes and other
+ * resources. Consequently, to avoid errors, the child process may only
+ * execute async-signal-safe operations until such time as one of the exec
+ * functions is called."
+ *
+ * opendir and readir are not async-signal-safe and can deadlock when
+ * called after fork or vfork (and before exec) so use closefrom syscall
+ * which is safe to call after forking.
+ */
+static int
+closeDescriptors(void)
+{
+#if defined(__FreeBSD__)
+    closefrom(FAIL_FILENO + 1);
+#else
+    int err;
+    RESTARTABLE(closefrom(FAIL_FILENO + 1), err);
+#endif
+    return 1;
+}
+#else
+
 static int
 isAsciiDigit(char c)
 {
@@ -104,6 +130,7 @@
 
     return 1;
 }
+#endif /* _BSDONLY_SOURCE */
 
 static int
 moveDescriptor(int fd_from, int fd_to)
