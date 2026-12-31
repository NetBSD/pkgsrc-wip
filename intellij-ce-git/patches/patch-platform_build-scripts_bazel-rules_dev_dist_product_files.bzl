$NetBSD$

Accept netbsd in the product-info.json/build.txt layout helpers: a NetBSD distribution has no production writer, it lays the files out like a Linux one.

--- platform/build-scripts/bazel-rules/dev_dist_product_files.bzl
+++ platform/build-scripts/bazel-rules/dev_dist_product_files.bzl
@@ -8,9 +8,10 @@
     """The directory of `product-info.json` and `build.txt` in the home, with a trailing `/`, or `""` for the home.
 
     The production writers own the rule. `MacDistributionBuilder.productInfoPathPrefix` is `Resources/`, and `""` for a
-    language server. `LinuxDistributionBuilder` and `WindowsDistributionBuilder` write both files at the root.
+    language server. `LinuxDistributionBuilder` and `WindowsDistributionBuilder` write both files at the root. A
+    NetBSD distribution has no production writer; it lays both files out like a Linux one.
     """
-    if os not in ("darwin", "linux", "windows"):
+    if os not in ("darwin", "linux", "netbsd", "windows"):
         fail("'%s' is not an OS token of platform_parts" % os)
     if os == "darwin" and not language_server:
         return "Resources/"
@@ -42,9 +43,9 @@
     below `<name>.app/Contents`, and `MacDistributionBuilder.layoutMacCli` keeps `bin` of a language server at the
     root. The native launcher expects the `Contents` level on macOS. It strips that level to find the Toolbox-style
     vmoptions file `<app>.vmoptions` beside the app. Every destination of a component and of the placement is relative
-    to the home.
+    to the home. A NetBSD distribution has no app bundle, so it keeps the root.
     """
-    if os not in ("darwin", "linux", "windows"):
+    if os not in ("darwin", "linux", "netbsd", "windows"):
         fail("'%s' is not an OS token of platform_parts" % os)
     if os == "darwin" and not language_server:
         return "Contents"
