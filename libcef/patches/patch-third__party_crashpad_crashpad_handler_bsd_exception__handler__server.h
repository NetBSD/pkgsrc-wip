$NetBSD: patch-third__party_crashpad_crashpad_handler_bsd_exception__handler__server.h,v 1.1 2026/11/18 00:00:00 root Exp $

BSD exception handler server header.

--- /dev/null
+++ third_party/crashpad/crashpad/handler/bsd/exception_handler_server.h
@@ -0,0 +1,121 @@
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
+#ifndef CRASHPAD_HANDLER_BSD_EXCEPTION_HANDLER_SERVER_H_
+#define CRASHPAD_HANDLER_BSD_EXCEPTION_HANDLER_SERVER_H_
+
+#include <stdint.h>
+#include <sys/socket.h>
+#include <sys/sockio.h>  // ucred
+
+#include <atomic>
+#include <memory>
+#include <unordered_map>
+
+#include "util/file/file_io.h"
+#include "util/linux/exception_handler_protocol.h"
+#include "util/misc/address_types.h"
+#include "util/misc/initialization_state_dcheck.h"
+#include "util/misc/uuid.h"
+
+namespace crashpad {
+
+//! \brief Runs the main exception-handling server in Crashpad's handler
+//!     process on BSDs.
+//!
+//! This is a `poll()`-based port of the Linux implementation that does not
+//! rely on `epoll`, `eventfd`, or `ptrace`. Because BSD crash reporting works
+//! through the kernel's own core-dump mechanism, this server accepts client
+//! connections, replies to credential checks and dump requests, but does not
+//! itself produce a minidump.
+class ExceptionHandlerServer {
+ public:
+  class Delegate {
+   public:
+    //! \brief Called on receipt of a crash dump request from a client.
+    virtual bool HandleException(
+        pid_t client_process_id,
+        uid_t client_uid,
+        const ExceptionHandlerProtocol::ClientInformation& info,
+        VMAddress requesting_thread_stack_address = 0,
+        pid_t* requesting_thread_id = nullptr,
+        UUID* local_report_id = nullptr) = 0;
+
+    //! \brief Called on the receipt of a crash dump request from a client for
+    //!     a crash that should be mediated by a PtraceBroker.
+    virtual bool HandleExceptionWithBroker(
+        pid_t client_process_id,
+        uid_t client_uid,
+        const ExceptionHandlerProtocol::ClientInformation& info,
+        int broker_sock,
+        UUID* local_report_id = nullptr) = 0;
+
+    virtual ~Delegate() {}
+  };
+
+  ExceptionHandlerServer();
+
+  ExceptionHandlerServer(const ExceptionHandlerServer&) = delete;
+  ExceptionHandlerServer& operator=(const ExceptionHandlerServer&) = delete;
+
+  ~ExceptionHandlerServer();
+
+  //! \brief Initializes this object.
+  bool InitializeWithClient(ScopedFileHandle sock, bool multiple_clients);
+
+  //! \brief Runs the exception-handling server.
+  void Run(Delegate* delegate);
+
+  //! \brief Stops a running exception-handling server.
+  void Stop();
+
+ private:
+  struct Event {
+    enum class Type {
+      // Used by Stop() to shutdown the server.
+      kShutdown,
+
+      // A message from a client on a private socket connection.
+      kClientMessage,
+
+      // A message from a client on a shared socket connection.
+      kSharedSocketMessage
+    };
+
+    Type type;
+    ScopedFileHandle fd;
+  };
+
+  void HandleEvent(Event* event, uint32_t event_type);
+  bool InstallClientSocket(ScopedFileHandle socket, Event::Type type);
+  bool UninstallClientSocket(Event* event);
+  bool ReceiveClientMessage(Event* event);
+  bool HandleCrashDumpRequest(
+      const ucred& creds,
+      const ExceptionHandlerProtocol::ClientInformation& client_info,
+      VMAddress requesting_thread_stack_address,
+      int client_sock,
+      bool multiple_clients);
+
+  std::unordered_map<int, std::unique_ptr<Event>> clients_;
+  std::unique_ptr<Event> shutdown_event_;
+  Delegate* delegate_;
+  ScopedFileHandle pollfd_;
+  std::atomic<bool> keep_running_;
+  InitializationStateDcheck initialized_;
+};
+
+}  // namespace crashpad
+
+#endif  // CRASHPAD_HANDLER_BSD_EXCEPTION_HANDLER_SERVER_H_
