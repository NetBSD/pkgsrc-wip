$NetBSD$

NetBSD 10.1 enables PaX MPROTECT (W^X) globally, so a binary without an
explicit exemption may not mmap or mprotect memory as writable+executable.
Without the exemption the HotSpot code cache commit fails during VM
initialization ("Could not reserve enough space in CodeHeap ..."), which
kills the interim jmod step of the build.  The paxctl +m post-link step in
make/common/native/Link.gmk is gated on OPENJDK_TARGET_OS_ENV ==
bsd.netbsd, but this platform.m4 never sets VAR_OS_ENV for BSD (it falls
back to plain "bsd"), so the exemption was never applied to any linked
binary.  Port the BSD subtype case from the battleblow jdk25u fork (used
by lang/openjdk25, whose binaries carry the "PaX: -mprotect" note and run
fine) so NetBSD builds get OS_ENV=bsd.netbsd.

--- make/autoconf/platform.m4.orig
+++ make/autoconf/platform.m4
@@ -209,6 +209,14 @@
     *bsd*)
       VAR_OS=bsd
       VAR_OS_TYPE=unix
+      case "$1" in
+        *freebsd*)
+          VAR_OS_ENV=bsd.freebsd ;;
+        *openbsd*)
+          VAR_OS_ENV=bsd.openbsd ;;
+        *netbsd*)
+          VAR_OS_ENV=bsd.netbsd ;;
+      esac
       ;;
     *cygwin*)
       VAR_OS=windows
