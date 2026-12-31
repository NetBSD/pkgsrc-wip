$NetBSD$

Provide a default ephemeral port range for BSD so sun.net.PortConfig does not throw InternalError; the native sysctl lookup may return -1 on NetBSD kernels that do not export net.inet.ip.portrange.

--- src/java.base/unix/classes/sun/net/PortConfig.java.orig	2026-12-22 22:07:46.859993173 +0300
+++ src/java.base/unix/classes/sun/net/PortConfig.java	2026-12-22 22:10:35.210525593 +0300
@@ -61,6 +61,14 @@
                 defaultLower = 32768;
                 defaultUpper = 65535;
                 break;
+            case BSD:
+                // NetBSD kernels may not export the net.inet.ip.portrange
+                // sysctls, in which case the native lookup returns -1 and
+                // these defaults are used; they match the range the kernel
+                // allocates ephemeral ports from.
+                defaultLower = 32768;
+                defaultUpper = 65535;
+                break;
             default:
                 throw new InternalError("sun.net.PortConfig: unsupported OS: " + OperatingSystem.current());
         }
