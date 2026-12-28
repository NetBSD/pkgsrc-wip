$NetBSD$

--- setup.py.orig	2000-11-11 11:11:11.000000000 +0000
+++ setup.py
@@ -9,7 +9,7 @@ import subprocess
 import argparse
 import subprocess
 
-from setuptools import setup, find_packages
+from setuptools import setup, find_namespace_packages
 from setuptools.command.install import install
 
 MIN_PYTHON_VERSION = "3.11.0"
@@ -30,16 +30,12 @@ version_spec.loader.exec_module(version_module)
 version_module = version = importlib.util.module_from_spec(version_spec)
 version_spec.loader.exec_module(version_module)
 
-data_files = []
+data_files = [
+    (os.path.join('share', 'applications'),               ['electrum.desktop']),
+    (os.path.join('share', 'pixmaps'),                    ['electrum/gui/icons/electrum.png']),
+    (os.path.join('share', 'icons/hicolor/128x128/apps'), ['electrum/gui/icons/electrum.png']),
+]
 
-if platform.system() in ['Linux', 'FreeBSD', 'DragonFly']:
-    # note: we can't use absolute paths here. see #7787
-    data_files += [
-        (os.path.join('share', 'applications'),               ['electrum.desktop']),
-        (os.path.join('share', 'pixmaps'),                    ['electrum/gui/icons/electrum.png']),
-        (os.path.join('share', 'icons/hicolor/128x128/apps'), ['electrum/gui/icons/electrum.png']),
-    ]
-
 extras_require = {
     'hardware': requirements_hw,
     'gui': ['pyqt6'],
@@ -63,7 +59,7 @@ setup(
     extras_require=extras_require,
     packages=(['electrum',]
               + [('electrum.'+pkg) for pkg in
-                 find_packages('electrum', exclude=["tests"])]),
+                 find_namespace_packages('electrum', exclude=["tests", "tests.*"])]),
     package_dir={
         'electrum': 'electrum'
     },
