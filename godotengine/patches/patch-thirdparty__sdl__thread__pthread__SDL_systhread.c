$NetBSD$

SDL_PLATFORM_LINUX defined but no SYS_gettid


--- thirdparty/sdl/thread/pthread/SDL_systhread.c.orig
+++ thirdparty/sdl/thread/pthread/SDL_systhread.c
@@ -31,14 +31,14 @@
 #endif
 #include <errno.h>
 
-#ifdef SDL_PLATFORM_LINUX
+#if defined(SDL_PLATFORM_LINUX) && defined(__linux__)
 #include <sys/time.h>
 #include <sys/resource.h>
 #include <sys/syscall.h>
 #include <unistd.h>
 
 #include "../../core/linux/SDL_dbus.h"
-#endif // SDL_PLATFORM_LINUX
+#endif // SDL_PLATFORM_LINUX && __linux__
 
 #if (defined(SDL_PLATFORM_LINUX) || defined(SDL_PLATFORM_ANDROID) || defined(SDL_PLATFORM_MACOS) || defined(SDL_PLATFORM_IOS)) && defined(HAVE_DLOPEN)
 #include <dlfcn.h>
@@ -243,7 +243,7 @@
         policy = pri_policy;
     }
 
-#ifdef SDL_PLATFORM_LINUX
+#if defined(SDL_PLATFORM_LINUX) && defined(__linux__)
     {
         pid_t linuxTid = syscall(SYS_gettid);
         return SDL_SetLinuxThreadPriorityAndPolicy(linuxTid, priority, policy);
@@ -278,7 +278,7 @@
         return SDL_SetError("pthread_setschedparam() failed");
     }
     return true;
-#endif // linux
+#endif // SDL_PLATFORM_LINUX && __linux__
 #endif // #if SDL_PLATFORM_RISCOS
 }
 
