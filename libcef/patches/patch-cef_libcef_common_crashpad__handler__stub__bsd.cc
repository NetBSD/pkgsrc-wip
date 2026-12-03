$NetBSD: patch-cef_libcef_common_crashpad__handler__stub__bsd.cc,v 1.1 2026/11/18 00:00:00 root Exp $

CEF crashpad handler stub for BSD.

--- /dev/null
+++ cef/libcef/common/crashpad_handler_stub_bsd.cc
@@ -0,0 +1,26 @@
+// Copyright 2024 The Chromium Embedded Framework Authors.
+// All rights reserved. Use of this source code is governed by a BSD-style
+// license that can be found in the LICENSE file.
+
+// On BSDs the crashpad handler process is not built (it relies on ucred /
+// SO_PASSCRED, which NetBSD does not provide). Crash reporting instead falls
+// back to the kernel's own core-dump facility. This stub provides the
+// crashpad::HandlerMain() symbol that CEF's crashpad_runner.cc references, so
+// that libcef links. It is never invoked at runtime because no handler process
+// is launched on BSDs.
+
+#include "base/logging.h"
+#include "handler/handler_main.h"
+
+namespace crashpad {
+
+int HandlerMain(int argc,
+                char* argv[],
+                const UserStreamDataSources* user_stream_sources) {
+  LOG(ERROR) << "crashpad::HandlerMain() was invoked on a BSD build, where the "
+                "crashpad handler process is not supported. Crash reporting "
+                "falls back to the kernel core-dump facility.";
+  return 1;
+}
+
+}  // namespace crashpad
