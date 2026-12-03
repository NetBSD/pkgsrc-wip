$NetBSD: patch-third__party_crashpad_crashpad_util_misc_paths__bsd.cc,v 1.1 2026/11/18 00:00:00 root Exp $

Crashpad Paths::Executable for BSD.

--- /dev/null
+++ third_party/crashpad/crashpad/util/misc/paths_bsd.cc
@@ -0,0 +1,44 @@
+// Copyright 2024 The Crashpad Authors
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
+#include "util/misc/paths.h"
+
+#include <limits.h>
+#include <unistd.h>
+
+#include <string>
+
+#include "base/logging.h"
+
+namespace crashpad {
+
+// static
+bool Paths::Executable(base::FilePath* path) {
+  std::string exe_path(PATH_MAX, std::string::value_type());
+  ssize_t exe_path_len =
+      readlink("/proc/self/exe", &exe_path[0], exe_path.size());
+  if (exe_path_len < 0) {
+    PLOG(ERROR) << "readlink";
+    return false;
+  } else if (static_cast<size_t>(exe_path_len) >= exe_path.size()) {
+    LOG(ERROR) << "readlink";
+    return false;
+  }
+
+  exe_path.resize(exe_path_len);
+  *path = base::FilePath(exe_path);
+  return true;
+}
+
+}  // namespace crashpad
