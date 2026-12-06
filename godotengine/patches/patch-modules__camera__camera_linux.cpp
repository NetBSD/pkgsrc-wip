$NetBSD$

videodev2 header


--- modules/camera/camera_linux.cpp
+++ modules/camera/camera_linux.cpp
@@ -38,6 +38,9 @@
 #include <sys/stat.h>
 #include <unistd.h>
 
+#include <cstring>
+#include <linux/videodev2.h>
+
 void CameraLinux::camera_thread_func(void *p_camera_linux) {
 	if (p_camera_linux) {
 		CameraLinux *camera_linux = (CameraLinux *)p_camera_linux;
