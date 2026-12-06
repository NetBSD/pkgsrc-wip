$NetBSD$

different getpeereid(3) specifics in NetBSD


--- platform/linuxbsd/wayland/wayland_embedder.cpp
+++ platform/linuxbsd/wayland/wayland_embedder.cpp
@@ -49,6 +49,13 @@
 #include <sys/file.h>
 #include <unistd.h>
 
+// NetBSD: CMSG_ALIGN in kernel, __CMSG_ALIGN for userspace
+#ifndef CMSG_ALIGN
+#ifdef __CMSG_ALIGN
+#define CMSG_ALIGN(n) __CMSG_ALIGN(n)
+#endif
+#endif
+
 #define WAYLAND_EMBED_ID_MAX 1000
 
 //#define WAYLAND_EMBED_DEBUG_LOGS_ENABLED
@@ -2967,15 +2974,23 @@
 		int new_fd = accept(proxy_socket, nullptr, nullptr);
 		ERR_FAIL_COND_MSG(new_fd == -1, "Failed to accept client.");
 
-		struct ucred cred = {};
-		socklen_t cred_size = sizeof cred;
-		getsockopt(new_fd, SOL_SOCKET, SO_PEERCRED, &cred, &cred_size);
+#if defined(__NetBSD__)
+		struct unpcbid peer_cred = {};
+		socklen_t peer_cred_size = sizeof peer_cred;
+		getsockopt(new_fd, SOL_LOCAL, LOCAL_PEEREID, &peer_cred, &peer_cred_size);
+		const pid_t peer_pid = peer_cred.unp_pid;
+#else
+		struct ucred peer_cred = {};
+		socklen_t peer_cred_size = sizeof peer_cred;
+		getsockopt(new_fd, SOL_SOCKET, SO_PEERCRED, &peer_cred, &peer_cred_size);
+		const pid_t peer_pid = peer_cred.pid;
+#endif
 
 		Client &client = clients.insert_new(new_fd, {})->value;
 
 		client.embedder = this;
 		client.socket = new_fd;
-		client.pid = cred.pid;
+		client.pid = peer_pid;
 
 		client.global_ids[DISPLAY_ID] = Client::GlobalIdInfo(DISPLAY_ID, nullptr);
 		client.local_ids[DISPLAY_ID] = DISPLAY_ID;
@@ -2998,11 +3013,11 @@
 				main_client->new_fake_object(new_local_id, &godot_embedded_client_interface, 1, eclient_data);
 
 				// godot_embedding_compositor::client(nu)
-				send_wayland_message(main_client->socket, local_id, 0, { new_local_id, (uint32_t)cred.pid });
+				send_wayland_message(main_client->socket, local_id, 0, { new_local_id, (uint32_t)peer_pid });
 			}
 		}
 
-		DEBUG_LOG_WAYLAND_EMBED(vformat("New client %d (pid %d) initialized.", client.socket, cred.pid));
+		DEBUG_LOG_WAYLAND_EMBED(vformat("New client %d (pid %d) initialized.", client.socket, peer_pid));
 		return;
 	}
 
