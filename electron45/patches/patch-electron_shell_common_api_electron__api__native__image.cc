$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/shell/common/api/electron_api_native_image.cc.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/shell/common/api/electron_api_native_image.cc
@@ -675,7 +675,7 @@ void Initialize(v8::Local<v8::Object> ex
   native_image.SetMethod<&NativeImage::CreateFromNamedImage>(
       "createFromNamedImage");
   native_image.SetMethod<&NativeImage::CreateMenuSymbol>("createMenuSymbol");
-#if !BUILDFLAG(IS_LINUX)
+#if !BUILDFLAG(IS_LINUX) && !BUILDFLAG(IS_BSD)
   native_image.SetMethod<&NativeImage::CreateThumbnailFromPath>(
       "createThumbnailFromPath");
 #endif
