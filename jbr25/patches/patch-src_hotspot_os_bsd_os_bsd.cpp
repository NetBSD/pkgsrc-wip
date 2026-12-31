$NetBSD$

NetBSD port: dll_load() used error_report without declaring it in the
non-Apple branch; Link_map needs <link_elf.h>; gettid() missed its final
return; HW_CPU_FREQ and xsw_usage are macOS/FreeBSD only. Also os::init
derived java_home by cutting one path component too many from the
libjvm.so path (<image>/lib/server/libjvm.so), so set_boot_path() looked
for <parent-of-image>/modules and the buildjdk VM died with "Failed
setting boot class path." during interim jmod creation; use the proven
BSD port truncation (libjvm.so / variant / lib only).

Also port thread CPU time support to NetBSD. JDK 25 dropped the
pthread_getcpuclockid() + clock_gettime() route the JDK 21 BSD port used,
so os::is_thread_cpu_time_supported() returned false and the Kotlin
compiler's PerformanceManager.initializeCurrentThread() -- which calls
setThreadCpuTimeEnabled(true) unconditionally -- died with "Thread CPU
time measurement is not supported". Re-add the NetBSD branch in
os::thread_cpu_time() using pthread_getcpuclockid() + clock_gettime()
(user+sys only; user-only stays unsupported, as on JDK 21) and report
support in os::is_thread_cpu_time_supported().

--- src/hotspot/os/bsd/os_bsd.cpp.orig
+++ src/hotspot/os/bsd/os_bsd.cpp
@@ -101,6 +101,12 @@
   #include <elf.h>
 #endif
 
+#ifdef __NetBSD__
+// NetBSD defines RTLD_DI_LINKMAP but the Link_map type is only
+// declared when <link_elf.h> is included explicitly.
+# include <link_elf.h>
+#endif
+
 #ifdef __APPLE__
   #include <mach/task_info.h>
   #include <mach-o/dyld.h>
@@ -372,7 +378,10 @@
 
     // Found the full path to libjvm.so.
     // Now cut the path to <java_home>/jre if we can.
-    *(strrchr(buf, '/')) = '\0'; // Get rid of /libjvm.so.
+    pslash = strrchr(buf, '/');
+    if (pslash != nullptr) {
+      *pslash = '\0';            // Get rid of /libjvm.so.
+    }
     pslash = strrchr(buf, '/');
     if (pslash != nullptr) {
       *pslash = '\0';            // Get rid of /{client|server|hotspot}.
@@ -382,11 +391,7 @@
     if (pslash != nullptr) {
       pslash = strrchr(buf, '/');
       if (pslash != nullptr) {
-        *pslash = '\0';          // Get rid of /<arch>.
-        pslash = strrchr(buf, '/');
-        if (pslash != nullptr) {
-          *pslash = '\0';        // Get rid of /lib.
-        }
+        *pslash = '\0';          // Get rid of /lib
       }
     }
     Arguments::set_java_home(buf);
@@ -859,6 +864,7 @@
   if (retval == -1) {
     return getpid();
   }
+  return retval;
 }
 
 intx os::current_thread_id() {
@@ -1114,6 +1120,11 @@
     return result;
   }
 
+  const char* error_report = ::dlerror();
+  if (error_report == nullptr) {
+    error_report = "dlerror returned no error description";
+  }
+
   Events::log_dll_message(nullptr, "Loading shared library %s failed, %s", filename, error_report);
   log_info(os)("shared library load of %s failed, %s", filename, error_report);
   int diag_msg_max_length=ebuflen-strlen(ebuf);
@@ -1422,14 +1433,18 @@
 }
 
 void os::get_summary_cpu_info(char* buf, size_t buflen) {
+  size_t size;
+#ifdef __APPLE__
+  // Only macOS reports CPU frequency via the hw.cpufrequency sysctl.
   unsigned int mhz;
-  size_t size = sizeof(mhz);
+  size = sizeof(mhz);
   int mib[] = { CTL_HW, HW_CPU_FREQ };
   if (sysctl(mib, 2, &mhz, &size, nullptr, 0) < 0) {
     mhz = 1;  // looks like an error but can be divided by
   } else {
     mhz /= 1000000;  // reported in millions
   }
+#endif
 
   char model[100];
   size = sizeof(model);
@@ -1453,14 +1468,20 @@
     // aarch64 CPU doesn't report its speed
     AARCH64_ONLY(snprintf(buf, buflen, "\"%s\" %s", model, machine));
   }
-#else
+#elif defined(__APPLE__)
   snprintf(buf, buflen, "\"%s\" %s %d MHz", model, machine, mhz);
+#else
+  // NetBSD and FreeBSD do not report CPU frequency via sysctl.
+  snprintf(buf, buflen, "%s %s", model, machine);
 #endif
 }
 
 void os::print_memory_info(outputStream* st) {
+#ifndef __NetBSD__
+  // struct xsw_usage exists only on macOS and FreeBSD.
   xsw_usage swap_usage;
   size_t size = sizeof(swap_usage);
+#endif
 
   st->print("Memory:");
   st->print(" %zuk page", os::vm_page_size()>>10);
@@ -1470,6 +1491,7 @@
   st->print("(" UINT64_FORMAT "k free)",
             os::available_memory() >> 10);
 
+#ifndef __NetBSD__
   if((sysctlbyname("vm.swapusage", &swap_usage, &size, nullptr, 0) == 0) || (errno == ENOMEM)) {
     if (size >= offset_of(xsw_usage, xsu_used)) {
       st->print(", swap " UINT64_FORMAT "k",
@@ -1478,6 +1500,7 @@
                 ((julong) swap_usage.xsu_avail) >> 10);
     }
   }
+#endif
 
   st->cr();
 }
@@ -2378,30 +2401,15 @@
 // the fast estimate available on the platform.
 
 jlong os::current_thread_cpu_time() {
-#ifdef __APPLE__
   return os::thread_cpu_time(Thread::current(), true /* user + sys */);
-#else
-  Unimplemented();
-  return 0;
-#endif
 }
 
 jlong os::thread_cpu_time(Thread* thread) {
-#ifdef __APPLE__
   return os::thread_cpu_time(thread, true /* user + sys */);
-#else
-  Unimplemented();
-  return 0;
-#endif
 }
 
 jlong os::current_thread_cpu_time(bool user_sys_cpu_time) {
-#ifdef __APPLE__
   return os::thread_cpu_time(Thread::current(), user_sys_cpu_time);
-#else
-  Unimplemented();
-  return 0;
-#endif
 }
 
 jlong os::thread_cpu_time(Thread *thread, bool user_sys_cpu_time) {
@@ -2425,6 +2433,24 @@
   } else {
     return ((jlong)tinfo.user_time.seconds * 1000000000) + ((jlong)tinfo.user_time.microseconds * (jlong)1000);
   }
+#elif defined(__NetBSD__)
+  // No Mach thread_info() here; NetBSD exposes a thread's CPU clock via
+  // pthread_getcpuclockid() + clock_gettime() (the route the JDK 21 BSD
+  // port took, dropped again in JDK 25).  Only user+sys time is reachable
+  // this way; user-only stays unsupported, as on JDK 21.
+  if (user_sys_cpu_time) {
+    pthread_t tid = thread->osthread()->pthread_id();
+    if (tid != nullptr) {
+      clockid_t clockid;
+      if (pthread_getcpuclockid(tid, &clockid) == 0) {
+        struct timespec tp;
+        if (::clock_gettime(clockid, &tp) == 0) {
+          return ((jlong) tp.tv_sec * (jlong)1000000000) + (jlong) tp.tv_nsec;
+        }
+      }
+    }
+  }
+  return -1;
 #else
   Unimplemented();
   return 0;
@@ -2447,7 +2473,7 @@
 }
 
 bool os::is_thread_cpu_time_supported() {
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__NetBSD__)
   return true;
 #else
   return false;
