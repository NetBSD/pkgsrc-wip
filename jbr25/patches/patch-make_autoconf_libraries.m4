$NetBSD$

Link libjvm with -lpthread on *BSD: on NetBSD the pthread functions live
in libpthread, not in libc (same as lang/openjdk25).

JBR 25.0.2 added a Wayland AWT peer whose configure check is mandatory on
every non-headless, non-windows/macosx target; the BSD port has no Wayland
support, so set NEEDS_LIB_WAYLAND=false on bsd (the peer itself is not
built there either - see the Gensrc.gmk / AwtLibraries.gmk patches).

--- make/autoconf/libraries.m4.orig	2026-12-22 09:09:00.065843116 +0300
+++ make/autoconf/libraries.m4	2026-12-22 09:09:00.069341016 +0300
@@ -61,7 +61,13 @@
       NEEDS_LIB_WAYLAND=false
     else
       NEEDS_LIB_SPEECHD=true
-      NEEDS_LIB_WAYLAND=true
+      # The BSD port is X11/xawt-only; JBR's Wayland AWT peer
+      # (libawt_wlawt) is Linux-only and does not build on *BSD.
+      if test "x$OPENJDK_TARGET_OS" = xbsd; then
+        NEEDS_LIB_WAYLAND=false
+      else
+        NEEDS_LIB_WAYLAND=true
+      fi
     fi
   fi
 
@@ -162,7 +168,7 @@
   fi
 
   # Threading library
-  if test "x$OPENJDK_TARGET_OS" = xlinux || test "x$OPENJDK_TARGET_OS" = xaix; then
+  if test "x$OPENJDK_TARGET_OS" = xlinux || test "x$OPENJDK_TARGET_OS" = xaix || test "x$OPENJDK_TARGET_OS" = xbsd; then
     BASIC_JVM_LIBS="$BASIC_JVM_LIBS $LIBPTHREAD"
   fi
 
