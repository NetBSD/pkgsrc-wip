$NetBSD$

The vendored serviceability-agent sources in src/jdk.hotspot.agent/bsd/
target the FreeBSD libproc API: libproc.h includes <proc_service.h> and
the code uses prgregset_t/prfpregset_t, none of which NetBSD provides
(NetBSD has <libproc.h> with a different struct proc_handle API, but no
proc_service.h and no <sys/procfs.h>; the linux proc_service.h is
unusable).  jdk25u therefore disables the serviceability agent on BSD
subtypes with INCLUDE_SA=false for bsd.openbsd and bsd.netbsd, which
filters jdk.hotspot.agent out of MODULES_FILTER (make/common/Modules.gmk)
and keeps the build from trying to compile libsaproc.  Port that
exclusion.  Consequence: the JDK ships without SA; JDWP-based IDE
debugging (jdk.jdwp.agent) is unaffected.  Adapting the bsd libsaproc
calls to NetBSD's libproc is tracked in TODO_sa.md.

--- make/autoconf/jdk-options.m4.orig
+++ make/autoconf/jdk-options.m4
@@ -188,6 +188,12 @@
   if test "x$OPENJDK_TARGET_CPU" = xs390x ; then
     INCLUDE_SA=false
   fi
+  if test "x$OPENJDK_TARGET_OS_ENV" = xbsd.openbsd ; then
+    INCLUDE_SA=false
+  fi
+  if test "x$OPENJDK_TARGET_OS_ENV" = xbsd.netbsd ; then
+    INCLUDE_SA=false
+  fi
   AC_SUBST(INCLUDE_SA)
 
   # Setup default CDS alignment. On platforms where one build may run on machines with different
