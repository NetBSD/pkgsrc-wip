$NetBSD: patch-third__party_crashpad_crashpad_util_bsd_socket.h,v 1.1 2026/11/18 00:00:00 root Exp $

BSD socket utilities for crashpad.

--- /dev/null
+++ third_party/crashpad/crashpad/util/bsd/socket.h
@@ -0,0 +1,70 @@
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
+#ifndef CRASHPAD_UTIL_BSD_SOCKET_H_
+#define CRASHPAD_UTIL_BSD_SOCKET_H_
+
+#include <sys/socket.h>
+#include <sys/types.h>
+
+#include <vector>
+
+#include "util/file/file_io.h"
+
+namespace crashpad {
+
+//! \brief Utilities for communicating over `SO_PASSCRED` enabled `AF_UNIX`
+//!     sockets on BSDs.
+//!
+//! This mirrors the Linux implementation in util/linux/socket.h but uses
+//! `struct ccred`, which is how NetBSD (and other BSDs) expose sender
+//! credentials to `recvmsg()`.
+class UnixCredentialSocket {
+ public:
+  UnixCredentialSocket() = delete;
+  UnixCredentialSocket(const UnixCredentialSocket&) = delete;
+  UnixCredentialSocket& operator=(const UnixCredentialSocket&) = delete;
+
+  //! \brief Creates an `AF_UNIX` family socket pair with `SO_PASSCRED` set on
+  //!     each socket.
+  //!
+  //! \param[out] s1 One end of the connected pair.
+  //! \param[out] s2 The other end of the connected pair.
+  //! \return `true` on success. Otherwise, `false` with a message logged.
+  static bool CreateCredentialSocketpair(ScopedFileHandle* s1,
+                                         ScopedFileHandle* s2);
+
+  //! \brief The maximum number of file descriptors that may be sent/received
+  //!     with `SendMsg()` or `RecvMsg()`.
+  static constexpr size_t kMaxSendRecvMsgFDs = 4;
+
+  //! \brief Wraps `sendmsg()` to send a message with file descriptors.
+  static int SendMsg(int fd,
+                     const void* buf,
+                     size_t buf_size,
+                     const int* fds = nullptr,
+                     size_t fd_count = 0);
+
+  //! \brief Wraps `recvmsg()` to receive a message with file descriptors and
+  //!     credentials.
+  static bool RecvMsg(int fd,
+                      void* buf,
+                      size_t buf_size,
+                      ucred* creds,
+                      std::vector<ScopedFileHandle>* fds = nullptr);
+};
+
+}  // namespace crashpad
+
+#endif  // CRASHPAD_UTIL_BSD_SOCKET_H_
