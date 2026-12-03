$NetBSD$

* Part of patchset to build chromium on NetBSD
* Based on OpenBSD's chromium patches, and
  pkgsrc's qt5-qtwebengine patches

--- gpu/command_buffer/client/test_shared_image_interface.cc	2026-11-18 21:39:21.221196780 +0300
+++ gpu/command_buffer/client/test_shared_image_interface.cc	2026-11-18 21:39:21.224148687 +0300
@@ -15,6 +15,7 @@
 #endif
 
 #include "base/check.h"
+#include "base/files/file_util.h"
 #include "base/notreached.h"
 #include "base/numerics/checked_math.h"
 #include "base/numerics/safe_conversions.h"
@@ -27,8 +28,12 @@
 #include "ui/gfx/gpu_fence.h"
 #include "ui/gfx/gpu_memory_buffer_handle.h"
 
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
 #include <linux/memfd.h>
+#else
+#include <fcntl.h>
+#endif
 #include <sys/mman.h>
 #include <unistd.h>
 #endif
@@ -426,7 +431,7 @@
   return image;
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 scoped_refptr<ClientSharedImage>
 TestSharedImageInterface::CreateNativePixmapBackedSharedImage(
     const SharedImageInfo& si_info,
@@ -446,7 +451,17 @@
     // Placeholder plane fd.
     const uint64_t plane_size =
         base::CheckMul(height_in_pixels, stride).ValueOrDie<uint64_t>();
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
     base::ScopedFD fd(memfd_create("test_shared_image", MFD_CLOEXEC));
+#else
+    base::FilePath tmpdir;
+    CHECK(base::GetTempDir(&tmpdir));
+    std::string tmpl = (tmpdir.Append("chromium_test_si_XXXXXX")).value();
+    int raw_fd = mkstemp(const_cast<char*>(tmpl.c_str()));
+    CHECK(raw_fd != -1);
+    unlink(tmpl.c_str());
+    base::ScopedFD fd(raw_fd);
+#endif
     CHECK(fd.is_valid());
     CHECK_EQ(ftruncate(fd.get(), plane_size), 0);
 
