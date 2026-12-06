$NetBSD$

--- cloudinit/distros/netbsd.py.orig	2026-07-27 14:56:24.000000000 +0000
+++ cloudinit/distros/netbsd.py
@@ -46,6 +46,7 @@ class NetBSD(cloudinit.distros.bsd.BSD):
     (N.B. OpenBSD inherits from this class.)
     """
 
+    usr_lib_exec = "/usr/pkg/libexec"
     ci_sudoers_fn = "/usr/pkg/etc/sudoers.d/90-cloud-init-users"
     group_add_cmd_prefix = ["groupadd"]
 
