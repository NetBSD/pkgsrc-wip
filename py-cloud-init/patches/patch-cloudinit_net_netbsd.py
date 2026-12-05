$NetBSD$

--- cloudinit/net/netbsd.py.orig	2026-07-27 14:56:24.000000000 +0000
+++ cloudinit/net/netbsd.py
@@ -31,9 +31,7 @@ class Renderer(cloudinit.net.bsd.BSDRenderer):
             LOG.debug("netbsd generate postcmd disabled")
             return
 
-        subp.subp(["service", "network", "restart"], capture=True)
-        if self.dhcp_interfaces():
-            subp.subp(["service", "dhcpcd", "restart"], capture=True)
+        LOG.debug("start_services on NetBSD ignored")
 
     def set_route(self, network, netmask, gateway):
         if network == "0.0.0.0":
