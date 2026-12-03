$NetBSD: patch-third__party_crashpad_crashpad_handler_handler__main__bsd.cc,v 1.1 2026/11/18 00:00:00 root Exp $

Minimal crashpad handler stub for BSD.

--- /dev/null
+++ third_party/crashpad/crashpad/handler/handler_main_bsd.cc
@@ -0,0 +1,38 @@
+// Copyright 2015 The Crashpad Authors
+//
+// Licensed under the Apache License, Version 2.0 (the "License");
+// you may not use this file except in compliance with the License.
+// You may obtain a copy of the License at
+//
+//     http://www.apache.org/licenses/LICENSE-2.0
+//
+// Unless required by applicable law or agreed to in writing, software
+// distributed under the License is distributed on an "AS IS" BASIS,
+// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
+// See the License for the specific language governing permissions and
+// limitations under the License.
+
+#include "handler/handler_main.h"
+
+#include <signal.h>
+
+#include "base/logging.h"
+
+namespace crashpad {
+
+int HandlerMain(int argc,
+                char* argv[],
+                const UserStreamDataSources* user_stream_sources) {
+  // On BSDs (NetBSD in particular) the full crashpad handler process is not
+  // available because the kernel does not provide struct ucred, SO_PASSCRED,
+  // or prctl. Crash reporting is handled minimally: the client installs POSIX
+  // signal handlers that log and re-raise, letting the kernel produce a core
+  // dump. This HandlerMain() exists only to satisfy link-time references from
+  // components that unconditionally depend on //third_party/crashpad/
+  // crashpad/handler.
+  LOG(ERROR) << "crashpad_handler is not supported on this platform; "
+             << "kernel core-dump facility handles crash dumps.";
+  return 1;
+}
+
+}  // namespace crashpad
