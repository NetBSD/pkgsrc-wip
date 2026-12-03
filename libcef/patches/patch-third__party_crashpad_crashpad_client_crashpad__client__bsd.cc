$NetBSD: patch-third__party_crashpad_crashpad_client_crashpad__client__bsd.cc,v 1.1 2026/11/18 00:00:00 root Exp $

Minimal crashpad client for BSD - installs signal handlers.

--- /dev/null
+++ third_party/crashpad/crashpad/client/crashpad_client_bsd.cc
@@ -0,0 +1,80 @@
+// Copyright 2024 The Crashpad Authors. All rights reserved.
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
+#include "client/crashpad_client.h"
+
+#include <signal.h>
+
+#include <set>
+
+#include "base/check_op.h"
+#include "base/logging.h"
+#include "build/build_config.h"
+#include "util/posix/signals.h"
+
+namespace crashpad {
+
+namespace {
+
+// On BSDs the Crashpad handler cannot ptrace-attach to a client process, so no
+// minidump is captured by Crashpad itself. The kernel's own core-dump facility
+// is responsible for producing a dump file. StartHandler() therefore does not
+// launch a handler process; it only installs signal handlers that log the
+// crash and re-raise the signal with its default disposition restored, so the
+// process terminates normally and the kernel writes a core file.
+
+void HandleCrashSignal(int sig, siginfo_t* siginfo, void* context) {
+  LOG(ERROR) << "crashpad: caught fatal signal " << sig
+             << "; kernel core-dump will handle the dump.";
+  Signals::RestoreHandlerAndReraiseSignalOnReturn(siginfo, nullptr);
+}
+
+void HandleTerminateSignal(int sig, siginfo_t* siginfo, void* context) {
+  LOG(WARNING) << "crashpad: caught termination signal " << sig;
+  Signals::RestoreHandlerAndReraiseSignalOnReturn(siginfo, nullptr);
+}
+
+bool g_handlers_installed = false;
+
+}  // namespace
+
+bool CrashpadClient::StartHandler(
+    const base::FilePath& handler,
+    const base::FilePath& database,
+    const base::FilePath& metrics_dir,
+    const std::string& url,
+    const std::map<std::string, std::string>& annotations,
+    const std::vector<std::string>& arguments,
+    bool restartable,
+    bool asynchronous_start,
+    const std::vector<base::FilePath>& attachments) {
+  DCHECK(!asynchronous_start);
+
+  if (g_handlers_installed) {
+    return true;
+  }
+
+  if (!Signals::InstallCrashHandlers(&HandleCrashSignal, 0, nullptr)) {
+    LOG(ERROR) << "crashpad: failed to install crash signal handlers";
+    return false;
+  }
+  if (!Signals::InstallTerminateHandlers(&HandleTerminateSignal, 0, nullptr)) {
+    LOG(ERROR) << "crashpad: failed to install terminate signal handlers";
+    return false;
+  }
+  g_handlers_installed = true;
+  return true;
+}
+
+}  // namespace crashpad
