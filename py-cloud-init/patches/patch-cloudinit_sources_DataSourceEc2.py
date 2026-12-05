$NetBSD$

--- cloudinit/sources/DataSourceEc2.py.orig	2026-07-27 14:56:24.000000000 +0000
+++ cloudinit/sources/DataSourceEc2.py
@@ -159,6 +159,9 @@ class DataSourceEc2(sources.DataSource):
             if util.is_FreeBSD():
                 LOG.debug("FreeBSD doesn't support running dhclient with -sf")
                 return False
+            if util.is_NetBSD():
+                LOG.debug("cloud-init doesn't support running NetBSD dhcpcd")
+                return False
             candidate_nics = net.find_candidate_nics()
             LOG.debug("Looking for the primary NIC in: %s", candidate_nics)
             if len(candidate_nics) < 1:
