$NetBSD$

--- cloudinit/config/cc_ntp.py.orig	2026-07-27 14:56:24.000000000 +0000
+++ cloudinit/config/cc_ntp.py
@@ -36,6 +36,7 @@ distros = [
     "freebsd",
     "mariner",
     "miraclelinux",
+    "netbsd",
     "openbsd",
     "openeuler",
     "OpenCloudOS",
@@ -173,6 +174,11 @@ DISTRO_CLIENT_CONFIG: Dict[str, Dict] = {
         "systemd-timesyncd": {
             "check_exe": "/usr/lib/systemd/systemd-timesyncd",
             "confpath": "/etc/systemd/timesyncd.conf",
+        },
+    },
+    "netbsd": {
+        "ntp": {
+            "service_name": "ntpd",
         },
     },
     "openbsd": {
