$NetBSD: patch-third__party_crashpad_crashpad_handler_bsd_crash__report__exception__handler.h,v 1.1 2026/11/18 00:00:00 root Exp $

BSD crash report exception handler header.

--- /dev/null
+++ third_party/crashpad/crashpad/handler/bsd/crash_report_exception_handler.h
@@ -0,0 +1,86 @@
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
+#ifndef CRASHPAD_HANDLER_BSD_CRASH_REPORT_EXCEPTION_HANDLER_H_
+#define CRASHPAD_HANDLER_BSD_CRASH_REPORT_EXCEPTION_HANDLER_H_
+
+#include <map>
+#include <string>
+#include <vector>
+
+#include "base/files/file_path.h"
+#include "client/crash_report_database.h"
+#include "handler/bsd/exception_handler_server.h"
+#include "handler/crash_report_upload_thread.h"
+#include "handler/user_stream_data_source.h"
+#include "util/linux/exception_handler_protocol.h"
+#include "util/misc/address_types.h"
+#include "util/misc/uuid.h"
+
+namespace crashpad {
+
+//! \brief An exception handler that records crash reports for exceptions on
+//!     BSDs.
+//!
+//! Because the Crashpad handler cannot ptrace-attach to a client on BSDs, this
+//! handler does not capture a minidump. Instead it records a report in the
+//! database (with process annotations) so that the crash is still tracked and,
+//! if an upload URL is configured, reported.
+class CrashReportExceptionHandler : public ExceptionHandlerServer::Delegate {
+ public:
+  //! \brief Creates a new object that will store crash reports in \a database.
+  CrashReportExceptionHandler(
+      CrashReportDatabase* database,
+      CrashReportUploadThread* upload_thread,
+      const std::map<std::string, std::string>* process_annotations,
+      const std::vector<base::FilePath>* attachments,
+      bool write_minidump_to_database,
+      bool write_minidump_to_log,
+      const UserStreamDataSources* user_stream_data_sources);
+
+  CrashReportExceptionHandler(const CrashReportExceptionHandler&) = delete;
+  CrashReportExceptionHandler& operator=(const CrashReportExceptionHandler&) =
+      delete;
+
+  ~CrashReportExceptionHandler() override;
+
+  // ExceptionHandlerServer::Delegate:
+
+  bool HandleException(pid_t client_process_id,
+                       uid_t client_uid,
+                       const ExceptionHandlerProtocol::ClientInformation& info,
+                       VMAddress requesting_thread_stack_address = 0,
+                       pid_t* requesting_thread_id = nullptr,
+                       UUID* local_report_id = nullptr) override;
+
+  bool HandleExceptionWithBroker(
+      pid_t client_process_id,
+      uid_t client_uid,
+      const ExceptionHandlerProtocol::ClientInformation& info,
+      int broker_sock,
+      UUID* local_report_id = nullptr) override;
+
+ private:
+  CrashReportDatabase* database_;  // weak
+  CrashReportUploadThread* upload_thread_;  // weak
+  const std::map<std::string, std::string>* process_annotations_;  // weak
+  const std::vector<base::FilePath>* attachments_;  // weak
+  bool write_minidump_to_database_;
+  bool write_minidump_to_log_;
+  const UserStreamDataSources* user_stream_data_sources_;  // weak
+};
+
+}  // namespace crashpad
+
+#endif  // CRASHPAD_HANDLER_BSD_CRASH_REPORT_EXCEPTION_HANDLER_H_
