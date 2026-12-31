$NetBSD$

NetBSD: expose the resource_util::OverrideAssetPath() declaration on BSD.

The definition (cef/libcef/common/resource_util.cc) is already compiled for
IS_LINUX||IS_BSD by patch-zcef_cef_libcef_common_resource__util.cc, and the
call site in chrome_main_delegate_cef.cc is extended to IS_BSD by
patch-zcef_cef_libcef_common_chrome_chrome__main__delegate__cef.cc, but the
header guard was left IS_LINUX-only.  Without it the call site fails to
compile on NetBSD: "no member named 'OverrideAssetPath' in namespace
'resource_util'" (libcef build 2026-12-25, ninja action 55118/55430).

--- cef/libcef/common/resource_util.h.orig
+++ cef/libcef/common/resource_util.h
@@ -21,7 +21,7 @@
 void OverrideUserDataDir(CefSettings* settings,
                          const base::CommandLine* command_line);
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 // Look for binary files (*.bin, *.dat, *.pak, chrome-sandbox, libGLESv2.so,
 // libEGL.so, locales/*.pak, swiftshader/*.so) next to libcef instead of the exe
 // on Linux. This is already the default on Windows.
