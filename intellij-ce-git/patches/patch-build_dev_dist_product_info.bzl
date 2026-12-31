$NetBSD$

Map the netbsd OS token to the netbsd name in product-info.json.

--- build/dev_dist_product_info.bzl
+++ build/dev_dist_product_info.bzl
@@ -14,6 +14,7 @@
     "aarch64": "arm64",
     "darwin": "mac",
     "linux": "linux",
+    "netbsd": "netbsd",
     "windows": "windows",
     "x64": "x86_64",
 }
