$NetBSD$

JBR's toolchain.m4 has no VALID_TOOLCHAINS_bsd entry, so on *BSD the valid
toolchain list is empty and configure aborts with "Toolchain type X is not
valid on this platform".  Also, OBJCOPY is looked up on Linux only, so on
*BSD $(OBJCOPY) stays empty and separate debug-info files (libjvm.debuginfo
etc.) cannot be created.  Add the bsd toolchain mapping and look up
objcopy on bsd as well, matching the battleblow jdk25u fork used by
lang/openjdk25.

--- make/autoconf/toolchain.m4.orig
+++ make/autoconf/toolchain.m4
@@ -40,6 +40,7 @@
 # These toolchains are valid on different platforms
 VALID_TOOLCHAINS_linux="gcc clang"
 VALID_TOOLCHAINS_macosx="clang"
+VALID_TOOLCHAINS_bsd="gcc clang"
 VALID_TOOLCHAINS_aix="clang"
 VALID_TOOLCHAINS_windows="microsoft"
 
@@ -736,7 +737,7 @@
 
   # objcopy is used for moving debug symbols to separate files when
   # full debug symbols are enabled.
-  if test "x$OPENJDK_TARGET_OS" = xlinux; then
+  if test "x$OPENJDK_TARGET_OS" = xlinux || test "x$OPENJDK_TARGET_OS" = xbsd; then
     UTIL_LOOKUP_TOOLCHAIN_PROGS(OBJCOPY, gobjcopy objcopy)
   fi
 
