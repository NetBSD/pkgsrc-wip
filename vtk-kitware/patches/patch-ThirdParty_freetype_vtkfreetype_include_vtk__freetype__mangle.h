$NetBSD$

avoid redefine

--- ThirdParty/freetype/vtkfreetype/include/vtk_freetype_mangle.h.orig	2026-12-31 14:01:01.000000000 +0900
+++ ThirdParty/freetype/vtkfreetype/include/vtk_freetype_mangle.h	2026-12-31 20:10:14.017835094 +0900
@@ -240,7 +240,9 @@
 #define tt_driver_class vtkfreetype_tt_driver_class
 #define TT_New_Context vtkfreetype_TT_New_Context
 #define TT_RunIns vtkfreetype_TT_RunIns
+#ifndef FT_MulFix
 #define FT_MulFix vtkfreetype_FT_MulFix
+#endif
 #define winfnt_driver_class vtkfreetype_winfnt_driver_class
 
 #endif
