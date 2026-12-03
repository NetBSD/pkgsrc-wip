$NetBSD: patch-components_crash_core_app_crashpad__bsd.cc,v 1.1 2026/11/18 00:00:00 root Exp $

BSD crash reporter - installs signal handlers, no handler process.

--- /dev/null
+++ components/crash/core/app/crashpad_bsd.cc
@@ -0,0 +1,100 @@
+// Copyright 2024 The Chromium Authors. All rights reserved.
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
+#include <signal.h>
+
+#include <vector>
+
+#include "base/check.h"
+#include "base/check_op.h"
+#include "base/logging.h"
+#include "build/build_config.h"
+#include "components/crash/core/app/crashpad.h"
+#include "third_party/crashpad/crashpad/util/posix/signals.h"
+
+namespace crash_reporter {
+namespace internal {
+
+namespace {
+
+// On BSDs the Crashpad handler cannot ptrace-attach to a client process, so no
+// minidump is captured by Crashpad itself. The kernel's own core-dump facility
+// is responsible for producing a dump file. Here we only install signal
+// handlers that log the crash and then re-raise the signal with its default
+// disposition restored, so the process terminates normally and the kernel
+// writes a core file.
+
+void HandleCrashSignal(int sig, siginfo_t* siginfo, void* context) {
+  // Logging is not async-signal-safe in general, but crashpad's own logging is
+  // used elsewhere in signal handlers; keep this minimal and safe.
+  LOG(ERROR) << "crash_reporter: caught fatal signal " << sig
+             << "; kernel core-dump will handle the dump.";
+  crashpad::Signals::RestoreHandlerAndReraiseSignalOnReturn(siginfo, nullptr);
+}
+
+void HandleTerminateSignal(int sig, siginfo_t* siginfo, void* context) {
+  LOG(WARNING) << "crash_reporter: caught termination signal " << sig;
+  crashpad::Signals::RestoreHandlerAndReraiseSignalOnReturn(siginfo, nullptr);
+}
+
+bool InstallCrashHandlers() {
+  if (!crashpad::Signals::InstallCrashHandlers(&HandleCrashSignal, 0,
+                                               nullptr)) {
+    return false;
+  }
+  if (!crashpad::Signals::InstallTerminateHandlers(&HandleTerminateSignal, 0,
+                                                   nullptr)) {
+    return false;
+  }
+  return true;
+}
+
+}  // namespace
+
+bool PlatformCrashpadInitialization(
+    bool initial_client,
+    bool browser_process,
+    bool embedded_handler,
+    const std::string& user_data_dir,
+    const base::FilePath& exe_path,
+    const std::vector<std::string>& initial_arguments,
+    const std::vector<base::FilePath>& attachments,
+    base::FilePath* database_path) {
+  DCHECK_EQ(initial_client, browser_process);
+  // Not used on BSDs.
+  DCHECK(!embedded_handler);
+  DCHECK(exe_path.empty());
+  DCHECK(initial_arguments.empty());
+  DCHECK(attachments.empty());
+
+  // No database is initialized (see crashpad.cc: on BSDs
+  // should_initialize_database_and_set_upload_policy is false), so leave the
+  // database path empty.
+  *database_path = base::FilePath();
+
+  if (!initial_client) {
+    // Subprocesses inherit the installed signal handlers from the browser via
+    // fork(); there is nothing additional to do here.
+    return true;
+  }
+
+  if (!InstallCrashHandlers()) {
+    LOG(ERROR) << "crash_reporter: failed to install crash signal handlers";
+    return false;
+  }
+  return true;
+}
+
+}  // namespace internal
+}  // namespace crash_reporter
