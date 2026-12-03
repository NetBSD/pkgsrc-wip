$NetBSD: patch-third__party_crashpad_crashpad_handler_bsd_exception__handler__server.cc,v 1.1 2026/11/18 00:00:00 root Exp $

BSD exception handler server implementation.

--- /dev/null
+++ third_party/crashpad/crashpad/handler/bsd/exception_handler_server.cc
@@ -0,0 +1,281 @@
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
+#include "handler/bsd/exception_handler_server.h"
+
+#include <errno.h>
+#include <poll.h>
+#include <sys/socket.h>
+#include <unistd.h>
+
+#include <vector>
+
+#include <utility>
+
+#include "base/check_op.h"
+#include "base/compiler_specific.h"
+#include "base/logging.h"
+#include "base/posix/eintr_wrapper.h"
+#include "util/file/file_io.h"
+#include "util/bsd/socket.h"
+
+namespace crashpad {
+
+namespace {
+
+// Log an error for a socket after a poll() failure.
+void LogSocketError(int sock) {
+  int err;
+  socklen_t err_len = sizeof(err);
+  if (getsockopt(sock, SOL_SOCKET, SO_ERROR, &err, &err_len) != 0) {
+    PLOG(ERROR) << "getsockopt";
+  } else {
+    errno = err;
+    PLOG(ERROR) << "poll error";
+  }
+}
+
+bool SendMessageToClient(
+    int client_sock,
+    ExceptionHandlerProtocol::ServerToClientMessage::Type type) {
+  ExceptionHandlerProtocol::ServerToClientMessage message = {};
+  message.type = type;
+  if (type ==
+      ExceptionHandlerProtocol::ServerToClientMessage::kTypeSetPtracer) {
+    message.pid = getpid();
+  }
+  return LoggingWriteFile(client_sock, &message, sizeof(message));
+}
+
+bool SendCredentials(int client_sock) {
+  ExceptionHandlerProtocol::ServerToClientMessage message = {};
+  message.type =
+      ExceptionHandlerProtocol::ServerToClientMessage::kTypeCredentials;
+  return UnixCredentialSocket::SendMsg(
+             client_sock, &message, sizeof(message)) == 0;
+}
+
+}  // namespace
+
+ExceptionHandlerServer::ExceptionHandlerServer()
+    : clients_(),
+      shutdown_event_(),
+      delegate_(nullptr),
+      pollfd_(),
+      keep_running_(true) {}
+
+ExceptionHandlerServer::~ExceptionHandlerServer() = default;
+
+bool ExceptionHandlerServer::InitializeWithClient(ScopedFileHandle sock,
+                                                  bool multiple_clients) {
+  INITIALIZATION_STATE_SET_INITIALIZING(initialized_);
+
+  // A self-pipe is used as the shutdown event so that Stop() can interrupt a
+  // blocking poll().
+  int fds[2];
+  if (socketpair(AF_UNIX, SOCK_STREAM, 0, fds) != 0) {
+    PLOG(ERROR) << "socketpair";
+    return false;
+  }
+  shutdown_event_ = std::make_unique<Event>();
+  shutdown_event_->type = Event::Type::kShutdown;
+  shutdown_event_->fd.reset(fds[1]);
+  pollfd_.reset(fds[0]);
+
+  if (!InstallClientSocket(std::move(sock),
+                           multiple_clients ? Event::Type::kSharedSocketMessage
+                                            : Event::Type::kClientMessage)) {
+    return false;
+  }
+
+  INITIALIZATION_STATE_SET_VALID(initialized_);
+  return true;
+}
+
+void ExceptionHandlerServer::Run(Delegate* delegate) {
+  INITIALIZATION_STATE_DCHECK_VALID(initialized_);
+  delegate_ = delegate;
+
+  while (keep_running_ && clients_.size() > 0) {
+    std::vector<struct pollfd> fds;
+    fds.reserve(clients_.size() + 1);
+
+    // The shutdown event is always the first entry so its index in `fds` is
+    // known when processing results.
+    struct pollfd shutdown_pollfd = {pollfd_.get(), POLLIN, 0};
+    fds.push_back(shutdown_pollfd);
+
+    for (auto& client : clients_) {
+      fds.push_back({client.second->fd.get(), POLLIN | POLLRDHUP, 0});
+    }
+
+    int res = HANDLE_EINTR(poll(fds.data(), fds.size(), -1));
+    if (res < 0) {
+      PLOG(ERROR) << "poll";
+      return;
+    }
+
+    bool shutdown_requested = false;
+    if (fds[0].revents & POLLIN) {
+      // Drain the self-pipe.
+      char buf[64];
+      while (IGNORE_EINTR(read(pollfd_.get(), buf, sizeof(buf))) > 0) {
+      }
+      shutdown_requested = true;
+    }
+
+    if (shutdown_requested) {
+      keep_running_ = false;
+      break;
+    }
+
+    for (size_t i = 1; i < fds.size(); ++i) {
+      auto& client = clients_[fds[i].fd];
+      HandleEvent(client.get(), fds[i].revents);
+    }
+  }
+}
+
+void ExceptionHandlerServer::Stop() {
+  keep_running_ = false;
+  if (shutdown_event_ && shutdown_event_->fd.is_valid()) {
+    uint64_t value = 1;
+    LoggingWriteFile(shutdown_event_->fd.get(), &value, sizeof(value));
+  }
+}
+
+void ExceptionHandlerServer::HandleEvent(Event* event, uint32_t event_type) {
+  DCHECK_NE(static_cast<int>(event->type),
+            static_cast<int>(Event::Type::kShutdown));
+
+  if (event_type & POLLERR) {
+    LogSocketError(event->fd.get());
+    UninstallClientSocket(event);
+    return;
+  }
+
+  if (event_type & POLLIN) {
+    if (!ReceiveClientMessage(event)) {
+      UninstallClientSocket(event);
+    }
+    return;
+  }
+
+  if (event_type & POLLHUP || event_type & POLLRDHUP) {
+    UninstallClientSocket(event);
+    return;
+  }
+
+  LOG(ERROR) << "Unexpected poll event 0x" << std::hex << event_type;
+  return;
+}
+
+bool ExceptionHandlerServer::InstallClientSocket(ScopedFileHandle socket,
+                                                 Event::Type type) {
+  // The handler may not have permission to set SO_PASSCRED on the socket, but
+  // it doesn't need to if the client has already set it.
+  int optval;
+  socklen_t optlen = sizeof(optval);
+  if (getsockopt(socket.get(), SOL_SOCKET, SO_PASSCRED, &optval, &optlen) !=
+      0) {
+    PLOG(ERROR) << "getsockopt";
+    return false;
+  }
+  if (!optval) {
+    optval = 1;
+    optlen = sizeof(optval);
+    if (setsockopt(socket.get(), SOL_SOCKET, SO_PASSCRED, &optval, optlen) !=
+        0) {
+      PLOG(ERROR) << "setsockopt";
+      return false;
+    }
+  }
+
+  auto event = std::make_unique<Event>();
+  event->type = type;
+  event->fd.reset(socket.release());
+
+  if (!clients_.insert(std::make_pair(event->fd.get(), std::move(event)))
+           .second) {
+    LOG(ERROR) << "duplicate descriptor";
+    return false;
+  }
+
+  return true;
+}
+
+bool ExceptionHandlerServer::UninstallClientSocket(Event* event) {
+  if (clients_.erase(event->fd.get()) != 1) {
+    LOG(ERROR) << "event not found";
+    return false;
+  }
+  return true;
+}
+
+bool ExceptionHandlerServer::ReceiveClientMessage(Event* event) {
+  ExceptionHandlerProtocol::ClientToServerMessage message;
+  ucred creds;
+  if (!UnixCredentialSocket::RecvMsg(
+          event->fd.get(), &message, sizeof(message), &creds)) {
+    return false;
+  }
+
+  switch (message.type) {
+    case ExceptionHandlerProtocol::ClientToServerMessage::kTypeCheckCredentials:
+      return SendCredentials(event->fd.get());
+
+    case ExceptionHandlerProtocol::ClientToServerMessage::kTypeCrashDumpRequest:
+      return HandleCrashDumpRequest(
+          creds,
+          message.client_info,
+          message.requesting_thread_stack_address,
+          event->fd.get(),
+          event->type == Event::Type::kSharedSocketMessage);
+  }
+
+  DCHECK(false);
+  LOG(ERROR) << "Unknown message type";
+  return false;
+}
+
+bool ExceptionHandlerServer::HandleCrashDumpRequest(
+    const ucred& creds,
+    const ExceptionHandlerProtocol::ClientInformation& client_info,
+    VMAddress requesting_thread_stack_address,
+    int client_sock,
+    bool multiple_clients) {
+  pid_t client_process_id = creds.pid;
+  pid_t requesting_thread_id = -1;
+  uid_t client_uid = creds.uid;
+
+  // On BSDs the handler does not ptrace-attach to the client to capture a
+  // minidump. The kernel's own core-dump facility is responsible for that.
+  // Here we simply notify the delegate (which records a crash report) and let
+  // the client know the request has been handled.
+  if (multiple_clients) {
+    return true;
+  }
+
+  delegate_->HandleException(client_process_id,
+                             client_uid,
+                             client_info,
+                             requesting_thread_stack_address,
+                             &requesting_thread_id);
+
+  return SendMessageToClient(
+      client_sock,
+      ExceptionHandlerProtocol::ServerToClientMessage::kTypeCrashDumpComplete);
+}
+
+}  // namespace crashpad
