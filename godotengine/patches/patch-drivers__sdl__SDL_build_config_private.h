$NetBSD$

Unlinuxify


--- drivers/sdl/SDL_build_config_private.h
+++ drivers/sdl/SDL_build_config_private.h
@@ -74,18 +74,35 @@
 #define SDL_TIMER_WINDOWS 1
 #define SDL_SENSOR_WINDOWS 1
 
-// Linux defines
+// Linux/BSD defines
 #elif defined(SDL_PLATFORM_LINUX)
 
+#if defined(__linux__)
 #define SDL_PLATFORM_PRIVATE_NAME "Linux"
+#elif defined(__NetBSD__)
+#define SDL_PLATFORM_PRIVATE_NAME "NetBSD"
+#elif defined(__FreeBSD__)
+#define SDL_PLATFORM_PRIVATE_NAME "FreeBSD"
+#elif defined(__OpenBSD__)
+#define SDL_PLATFORM_PRIVATE_NAME "OpenBSD"
+#else
+#error "Unsupported platform"
+#endif
 #define SDL_PLATFORM_UNIX 1
 
 #define HAVE_STDIO_H 1
 #define HAVE_LIBC 1
-#define HAVE_LINUX_INPUT_H 1
 #define HAVE_POLL 1
 
+#define SDL_LOADSO_DLOPEN 1
+#define SDL_TIMER_UNIX 1
+#define SDL_JOYSTICK_HIDAPI 1
+#define SDL_THREAD_PTHREAD 1
+#define SDL_FILESYSTEM_DUMMY 1
+#define SDL_FSOPS_DUMMY 1
+
 #ifdef __linux__
+#define HAVE_LINUX_INPUT_H 1
 #define HAVE_INOTIFY 1
 #define HAVE_INOTIFY_INIT1 1
 // Don't add these defines, for some reason they mess with C#'s ability
@@ -93,7 +110,10 @@
 //#define HAVE_GETENV 1
 //#define HAVE_SETENV 1
 //#define HAVE_UNSETENV 1
-#endif
+
+#define SDL_HAPTIC_LINUX 1
+#define SDL_JOYSTICK_LINUX 1
+#define SDL_INPUT_LINUXEV 1
 
 #ifdef DBUS_ENABLED
 #define HAVE_DBUS_DBUS_H 1
@@ -108,14 +128,15 @@
 #define SDL_UDEV_DYNAMIC "libudev.so.1"
 #endif
 #endif
+#else
+// BSD: use HIDAPI for joysticks; Linux evdev/js backends are unavailable.
+#define SDL_HAPTIC_DUMMY 1
 
-#define SDL_LOADSO_DLOPEN 1
-#define SDL_HAPTIC_LINUX 1
-#define SDL_TIMER_UNIX 1
-#define SDL_JOYSTICK_LINUX 1
-#define SDL_JOYSTICK_HIDAPI 1
-#define SDL_INPUT_LINUXEV 1
-#define SDL_THREAD_PTHREAD 1
+#ifdef DBUS_ENABLED
+#define HAVE_DBUS_DBUS_H 1
+#define SDL_USE_LIBDBUS 1
+#endif
+#endif
 
 // macOS defines
 #elif defined(SDL_PLATFORM_MACOS)
