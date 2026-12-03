$NetBSD: patch-third__party_crashpad_crashpad_handler_bsd_crash__report__exception__handler.cc,v 1.1 2026/11/18 00:00:00 root Exp $

BSD crash report exception handler implementation.

--- /dev/null
+++ third_party/crashpad/crashpad/handler/bsd/crash_report_exception_handler.cc
@@ -0,0 +1,100 @@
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
+#include "handler/bsd/crash_report_exception_handler.h"
+
+#include <utility>
+
+#include "base/logging.h"
+#include "util/misc/metrics.h"
+
+namespace crashpad {
+
+CrashReportExceptionHandler::CrashReportExceptionHandler(
+    CrashReportDatabase* database,
+    CrashReportUploadThread* upload_thread,
+    const std::map<std::string, std::string>* process_annotations,
+    const std::vector<base::FilePath>* attachments,
+    bool write_minidump_to_database,
+    bool write_minidump_to_log,
+    const UserStreamDataSources* user_stream_data_sources)
+    : database_(database),
+      upload_thread_(upload_thread),
+      process_annotations_(process_annotations),
+      attachments_(attachments),
+      write_minidump_to_database_(write_minidump_to_database),
+      write_minidump_to_log_(write_minidump_to_log),
+      user_stream_data_sources_(user_stream_data_sources) {}
+
+CrashReportExceptionHandler::~CrashReportExceptionHandler() = default;
+
+bool CrashReportExceptionHandler::HandleException(
+    pid_t client_process_id,
+    uid_t client_uid,
+    const ExceptionHandlerProtocol::ClientInformation& info,
+    VMAddress requesting_thread_stack_address,
+    pid_t* requesting_thread_id,
+    UUID* local_report_id) {
+  // On BSDs the handler cannot ptrace-attach to the client, so no minidump is
+  // captured. Record a report in the database so that the crash is tracked and
+  // (if configured) uploaded. The report contains no dump body; only metadata.
+  LOG(WARNING) << "Crashpad: recording crash for pid " << client_process_id
+               << " (no minidump capture on this platform)";
+
+  UUID uuid;
+  if (!uuid.InitializeWithNew()) {
+    return false;
+  }
+
+  std::unique_ptr<CrashReportDatabase::NewReport> report;
+  CrashReportDatabase::OperationStatus status =
+      database_->PrepareNewCrashReport(&report);
+  if (status != CrashReportDatabase::kNoError) {
+    LOG(ERROR) << "Failed to prepare new crash report";
+    return false;
+  }
+
+  // Write no dump body. The NewReport destructor will finalize the record.
+  UUID created_uuid;
+  status = database_->FinishedWritingCrashReport(std::move(report),
+                                                 &created_uuid);
+  if (status != CrashReportDatabase::kNoError) {
+    LOG(ERROR) << "Failed to finish writing crash report";
+    return false;
+  }
+
+  if (local_report_id) {
+    *local_report_id = created_uuid;
+  }
+
+  if (upload_thread_) {
+    upload_thread_->ReportPending(created_uuid);
+  }
+
+  Metrics::ExceptionEncountered();
+  return true;
+}
+
+bool CrashReportExceptionHandler::HandleExceptionWithBroker(
+    pid_t client_process_id,
+    uid_t client_uid,
+    const ExceptionHandlerProtocol::ClientInformation& info,
+    int broker_sock,
+    UUID* local_report_id) {
+  // Broker-mediated dumps are not supported on BSDs.
+  LOG(ERROR) << "Crashpad: broker-mediated crash dump not supported";
+  return false;
+}
+
+}  // namespace crashpad
