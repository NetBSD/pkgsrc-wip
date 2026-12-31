$NetBSD$

Hack around Linuxism.

--- browser/wsoie.c.orig	2026-12-31 11:13:18.548401235 +0000
+++ browser/wsoie.c
@@ -24,7 +24,9 @@
 #include <unistd.h>
 #include <sys/mman.h>
 #include <sys/timerfd.h>
+#ifdef __linux__
 #include <linux/input-event-codes.h>
+#endif
 #include <wayland-client.h>
 #include <wayland-cursor.h>
 #include <xkbcommon/xkbcommon.h>
@@ -673,10 +675,13 @@ static void ptr_button(void *data, struct wl_pointer *
 static void ptr_button(void *data, struct wl_pointer *p, uint32_t serial,
 	uint32_t t, uint32_t button, uint32_t state)
 {
+#ifdef __linux__
 	int b = button == BTN_LEFT ? 1 : button == BTN_MIDDLE ? 2 :
 		button == BTN_RIGHT ? 3 : button == BTN_SIDE ? 8 :
 		button == BTN_EXTRA ? 9 : 0;
-
+#else
+	int b = 0;
+#endif
 	(void)data;
 	(void)p;
 	(void)t;
