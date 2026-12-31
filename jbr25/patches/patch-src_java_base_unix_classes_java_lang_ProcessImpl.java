$NetBSD$

Teach java.lang.ProcessImpl about OperatingSystem.BSD. The native side is fully ported (forkAndExec via posix_spawn/jspawnhelper, ProcessHandleImpl_bsd.c, generic waitpid/kill paths), but the three Java-level platform switches rejected BSD with AssertionError.

--- src/java.base/unix/classes/java/lang/ProcessImpl.java.orig	2026-12-22 22:07:46.852031896 +0300
+++ src/java.base/unix/classes/java/lang/ProcessImpl.java	2026-12-22 22:10:35.194455866 +0300
@@ -116,6 +116,7 @@
                 }
                 case AIX:
                 case MACOS:
+                case BSD:
                     if (lm != LaunchMechanism.VFORK) {
                         return lm; // All but VFORK are valid
                     }
@@ -327,6 +328,7 @@
         switch (OperatingSystem.current()) {
             case LINUX:
             case MACOS:
+            case BSD:
                 stdin = (fds[0] == -1) ?
                         ProcessBuilder.NullOutputStream.INSTANCE :
                         new ProcessPipeOutputStream(fds[0]);
@@ -460,6 +462,7 @@
             case LINUX:
             case MACOS:
             case AIX:
+            case BSD:
                 // There is a risk that pid will be recycled, causing us to
                 // kill the wrong process!  So we only terminate processes
                 // that appear to still be running.  Even with this check,
