$NetBSD$

Switch from pkg_resources to importlib.

Based on <https://github.com/achillean/shodan-python/pull/209>.

--- shodan/__main__.py.orig	2023-08-15 17:51:57.000000000 +0000
+++ shodan/__main__.py
@@ -28,9 +28,9 @@ import csv
 
 import click
 import csv
+import importlib.metadata
 import os
 import os.path
-import pkg_resources
 import shodan
 import shodan.helpers as helpers
 import threading
@@ -50,7 +50,6 @@ from click_plugins import with_plugins
 
 # Allow 3rd-parties to develop custom commands
 from click_plugins import with_plugins
-from pkg_resources import iter_entry_points
 
 # Large subcommands are stored in separate modules
 from shodan.cli.alert import alert
@@ -78,7 +77,7 @@ except NameError:
 
 # Define the main entry point for all of our commands
 # and expose a way for 3rd-party plugins to tie into the Shodan CLI.
-@with_plugins(iter_entry_points('shodan.cli.plugins'))
+@with_plugins(importlib.metadata.entry_points(group='shodan.cli.plugins'))
 @click.group(context_settings=CONTEXT_SETTINGS)
 def main():
     pass
@@ -942,7 +941,7 @@ def version():
 @main.command()
 def version():
     """Print version of this tool."""
-    print(pkg_resources.get_distribution("shodan").version)
+    print(importlib.metadata.version("shodan"))
 
 
 if __name__ == '__main__':
