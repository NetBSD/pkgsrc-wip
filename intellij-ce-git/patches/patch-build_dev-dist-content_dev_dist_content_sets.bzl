$NetBSD$

Add the netbsd_x64 JCEF, JNA and VCS plugin components to the two dev distribution content sets.

--- build/dev-dist-content/dev_dist_content_sets.bzl
+++ build/dev-dist-content/dev_dist_content_sets.bzl
@@ -22,6 +22,7 @@
                 "darwin_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_darwin_x64_component",
                 "linux_aarch64": "//plugins/jcef/plugin:intellij.jcef.plugin_linux_aarch64_component",
                 "linux_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_linux_x64_component",
+                "netbsd_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_netbsd_x64_component",
                 "windows_aarch64": "//plugins/jcef/plugin:intellij.jcef.plugin_windows_aarch64_component",
                 "windows_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_windows_x64_component",
             },
@@ -31,6 +32,7 @@
                 "darwin_x64": "//plugins/jna/plugin:intellij.jna.plugin_darwin_x64_component",
                 "linux_aarch64": "//plugins/jna/plugin:intellij.jna.plugin_linux_aarch64_component",
                 "linux_x64": "//plugins/jna/plugin:intellij.jna.plugin_linux_x64_component",
+                "netbsd_x64": "//plugins/jna/plugin:intellij.jna.plugin_netbsd_x64_component",
                 "windows_aarch64": "//plugins/jna/plugin:intellij.jna.plugin_windows_aarch64_component",
                 "windows_x64": "//plugins/jna/plugin:intellij.jna.plugin_windows_x64_component",
             },
@@ -66,6 +68,7 @@
                 "darwin_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_darwin_x64_component",
                 "linux_aarch64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_linux_aarch64_component",
                 "linux_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_linux_x64_component",
+                "netbsd_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_netbsd_x64_component",
                 "windows_aarch64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_windows_aarch64_component",
                 "windows_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_windows_x64_component",
             },
@@ -146,6 +149,7 @@
                 "darwin_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_darwin_x64_component",
                 "linux_aarch64": "//plugins/jcef/plugin:intellij.jcef.plugin_linux_aarch64_component",
                 "linux_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_linux_x64_component",
+                "netbsd_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_netbsd_x64_component",
                 "windows_aarch64": "//plugins/jcef/plugin:intellij.jcef.plugin_windows_aarch64_component",
                 "windows_x64": "//plugins/jcef/plugin:intellij.jcef.plugin_windows_x64_component",
             },
@@ -155,6 +159,7 @@
                 "darwin_x64": "//plugins/jna/plugin:intellij.jna.plugin_darwin_x64_component",
                 "linux_aarch64": "//plugins/jna/plugin:intellij.jna.plugin_linux_aarch64_component",
                 "linux_x64": "//plugins/jna/plugin:intellij.jna.plugin_linux_x64_component",
+                "netbsd_x64": "//plugins/jna/plugin:intellij.jna.plugin_netbsd_x64_component",
                 "windows_aarch64": "//plugins/jna/plugin:intellij.jna.plugin_windows_aarch64_component",
                 "windows_x64": "//plugins/jna/plugin:intellij.jna.plugin_windows_x64_component",
             },
@@ -190,6 +195,7 @@
                 "darwin_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_darwin_x64_component",
                 "linux_aarch64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_linux_aarch64_component",
                 "linux_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_linux_x64_component",
+                "netbsd_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_netbsd_x64_component",
                 "windows_aarch64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_windows_aarch64_component",
                 "windows_x64": "//platform/vcs/plugin:intellij.platform.vcs.plugin_windows_x64_component",
             },
