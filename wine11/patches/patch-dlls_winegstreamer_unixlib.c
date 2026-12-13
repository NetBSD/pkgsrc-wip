$NetBSD$

Rename popcount due to name collision

--- dlls/winegstreamer/unixlib.c.orig	2026-10-30 20:52:31.000000000 +0000
+++ dlls/winegstreamer/unixlib.c
@@ -245,7 +245,7 @@ bool push_event(GstPad *pad, GstEvent *e
     return true;
 }
 
-static ULONG popcount(ULONG val)
+static ULONG gstreamer_popcount(ULONG val)
 {
 #if HAVE___BUILTIN_POPCOUNT
     return __builtin_popcount(val);
@@ -291,7 +291,7 @@ NTSTATUS wg_init_gstreamer(void *arg)
 
     if (!NtQueryInformationProcess(GetCurrentProcess(),
             ProcessAffinityMask, &process_mask, sizeof(process_mask), NULL))
-        thread_count = popcount(process_mask);
+        thread_count = gstreamer_popcount(process_mask);
     else
         thread_count = 0;
 
