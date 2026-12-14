$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- ui/gtk/gtk_compat.cc.orig	2026-08-17 18:32:36.000000000 +0000
+++ ui/gtk/gtk_compat.cc
@@ -155,12 +155,21 @@ bool LoadGtkImpl(ui::LinuxUiBackend back
   // If GTK3 or GTK4 is somehow already loaded, then the preloaded library must
   // be used, because GTK3 and GTK4 have conflicting symbols and cannot be
   // loaded simultaneously.
+#if BUILDFLAG(IS_BSD)
+  if (dlopen("libgtk-3.so", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
+    return LoadGtk3();
+  }
+  if (dlopen("libgtk-4.so", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
+    return LoadGtk4();
+  }
+#else
   if (dlopen("libgtk-3.so.0", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
     return LoadGtk3();
   }
   if (dlopen("libgtk-4.so.1", RTLD_LAZY | RTLD_GLOBAL | RTLD_NOLOAD)) {
     return LoadGtk4();
   }
+#endif
 
   auto* cmd = base::CommandLine::ForCurrentProcess();
   unsigned int gtk_version;
