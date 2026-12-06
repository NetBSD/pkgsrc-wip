$NetBSD$

Prefer the system libjpeg-turbo.

--- cmake/FindJpegTurbo.cmake.orig
+++ cmake/FindJpegTurbo.cmake
@@ -20,6 +20,16 @@
 
 else()
 
+  find_library(LIBJPEG_TURBO_LIBRARY NAMES jpeg)
+  find_path(LIBJPEG_TURBO_INCLUDE_DIRS NAMES jpeglib.h)
+
+  if(LIBJPEG_TURBO_LIBRARY AND LIBJPEG_TURBO_INCLUDE_DIRS)
+    add_library(libjpeg-turbo STATIC IMPORTED)
+    set_target_properties(libjpeg-turbo PROPERTIES
+      IMPORTED_LOCATION ${LIBJPEG_TURBO_LIBRARY}
+      INTERFACE_INCLUDE_DIRECTORIES ${LIBJPEG_TURBO_INCLUDE_DIRS})
+  else()
+
   if(WIN32)
     set(LIBJPEG_TURBO_STATIC_SUFFIX "-static")
   else()
@@ -58,5 +68,7 @@
     IMPORTED_LOCATION ${LIBJPEG_TURBO_LIBRARY}
     INTERFACE_INCLUDE_DIRECTORIES ${LIBJPEG_TURBO_INCLUDE_DIRS})
   add_dependencies(libjpeg-turbo libjpeg-turbo-project)
+
+  endif()
 
 endif()
