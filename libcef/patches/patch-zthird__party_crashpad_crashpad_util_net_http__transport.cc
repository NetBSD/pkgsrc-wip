$NetBSD$

* Part of patchset to build chromium on NetBSD
* Based on OpenBSD's chromium patches, and
  pkgsrc's qt5-qtwebengine patches

--- third_party/crashpad/crashpad/util/net/http_transport.cc.orig
+++ third_party/crashpad/crashpad/util/net/http_transport.cc
@@ -16,6 +16,7 @@
 
 #include <utility>
 
+#include "build/build_config.h"
 #include "util/net/http_body.h"
 
 namespace crashpad {
@@ -56,4 +57,12 @@
   root_ca_certificate_path_ = cert;
 }
 
+#if BUILDFLAG(IS_BSD)
+// No HTTPTransport variant is built on BSD, so stub Create(); callers
+// null-check the result and report a permanent failure (no crash upload).
+std::unique_ptr<HTTPTransport> HTTPTransport::Create() {
+  return nullptr;
+}
+#endif  // BUILDFLAG(IS_BSD)
+
 }  // namespace crashpad
