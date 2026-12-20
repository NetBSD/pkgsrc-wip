$NetBSD$

Define missing constants

--- dlls/ntdll/unix/signal_x86_64.c.orig	2026-10-30 20:52:31.000000000 +0000
+++ dlls/ntdll/unix/signal_x86_64.c
@@ -63,6 +63,7 @@
 #ifdef HAVE_SYS_UCONTEXT_H
 # include <sys/ucontext.h>
 #endif
+# include <errno.h>
 #ifdef __APPLE__
 # include <mach/mach.h>
 /* _thread_set_tsd_base is private API for setting GSBASE, added in macOS 10.12.
@@ -237,6 +238,8 @@ __ASM_GLOBAL_FUNC( modify_ldt,
 
 #elif defined(__NetBSD__)
 
+# include <machine/segments.h>  // TODO: not sure about this yet. Probably not needed
+
 #define RAX_sig(context)    ((context)->uc_mcontext.__gregs[_REG_RAX])
 #define RBX_sig(context)    ((context)->uc_mcontext.__gregs[_REG_RBX])
 #define RCX_sig(context)    ((context)->uc_mcontext.__gregs[_REG_RCX])
@@ -263,7 +266,7 @@ __ASM_GLOBAL_FUNC( modify_ldt,
 #define RSP_sig(context)    (*((unsigned long*)&(context)->uc_mcontext.__gregs[_REG_URSP]))
 #define TRAP_sig(context)   ((context)->uc_mcontext.__gregs[_REG_TRAPNO])
 #define ERROR_sig(context)  ((context)->uc_mcontext.__gregs[_REG_ERR])
-#define FPU_sig(context)    ((void *)((context)->uc_mcontext.__fpregs))
+#define FPU_sig(context)    ((void *)(&(context)->uc_mcontext.__fpregs))
 #define XState_sig(context) NULL
 
 #elif defined (__APPLE__)
@@ -348,8 +351,13 @@ enum i386_trap_code
     TRAP_x86_PAGEFLT    = T_PAGEFLT,    /* Page fault */
     TRAP_x86_ARITHTRAP  = T_ARITHTRAP,  /* Floating point exception */
     TRAP_x86_ALIGNFLT   = T_ALIGNFLT,   /* Alignment check exception */
+#if defined(__NetBSD__)
+    TRAP_x86_MCHK       = T_MCA,        /* Machine check exception */
+    TRAP_x86_CACHEFLT   = T_XMM         /* Cache flush exception */
+#else    
     TRAP_x86_MCHK       = T_MCHK,       /* Machine check exception */
     TRAP_x86_CACHEFLT   = T_XMMFLT      /* Cache flush exception */
+#endif
 #else
     TRAP_x86_DIVIDE     = 0,   /* Division by zero exception */
     TRAP_x86_TRCTRAP    = 1,   /* Single-step exception */
@@ -2642,8 +2650,20 @@ void ldt_set_entry( WORD sel, LDT_ENTRY 
         perror("i386_set_ldt");
         exit(1);
     }
+#elif defined(__NetBSD__)
+    // TODO this won't compile on i386
+    // need to ifdef it
+    struct x86_64_set_ldt_args p;
+    p.start = sel >> 3;
+    p.desc = (union descriptor *)&entry;
+    p.num   = 1;
+    if (sysarch(X86_SET_LDT, &p) == -1)
+    {
+        perror("i386_set_ldt...");
+        exit(1);
+    }
 #else
-    fprintf( stderr, "No LDT support on this platform\n" );
+    fprintf( stderr, "No LDT support on this platform x64\n" );
     exit(1);
 #endif
 }
