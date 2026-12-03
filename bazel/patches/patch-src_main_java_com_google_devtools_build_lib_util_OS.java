$NetBSD: patch-src_main_java_com_google_devtools_build_lib_util_OS.java,v 1.4 2026/11/06 00:00:00 wiz Exp $

# Add a NETBSD enum constant to OS and include it in POSIX_COMPATIBLE so that
# NetBSD is treated as a first-class POSIX platform throughout the codebase.

--- src/main/java/com/google/devtools/build/lib/util/OS.java.orig
+++ src/main/java/com/google/devtools/build/lib/util/OS.java
@@ -21,12 +21,13 @@
 public enum OS {
   DARWIN("osx", "Mac OS X"),
   FREEBSD("freebsd", "FreeBSD"),
+  NETBSD("netbsd", "NetBSD"),
   OPENBSD("openbsd", "OpenBSD"),
   LINUX("linux", "Linux"),
   WINDOWS("windows", "Windows"),
   UNKNOWN("unknown", "");
 
-  private static final EnumSet<OS> POSIX_COMPATIBLE = EnumSet.of(DARWIN, FREEBSD, OPENBSD, LINUX);
+  private static final EnumSet<OS> POSIX_COMPATIBLE = EnumSet.of(DARWIN, FREEBSD, NETBSD, OPENBSD, LINUX);
 
   private final String canonicalName;
   private final String detectionName;
