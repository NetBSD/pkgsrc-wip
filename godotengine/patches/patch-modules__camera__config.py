$NetBSD$

Do not build the camera module on NetBSD.

--- modules/camera/config.py
+++ modules/camera/config.py
@@ -1,7 +1,7 @@
 def can_build(env, platform):
     import sys
 
-    if sys.platform.startswith("freebsd") or sys.platform.startswith("openbsd"):
+    if sys.platform.startswith(("freebsd", "openbsd", "netbsd")):
         return False
     return (
         platform == "macos"
