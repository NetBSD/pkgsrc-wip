$NetBSD$

Teach the idea_community_dist rule about the netbsd target OS: bundle no runtime (the pkgsrc package runs the system JBR), add the _netbsd constraint attribute, and skip the runtime file check.

--- build/intellij_dev.bzl
+++ build/intellij_dev.bzl
@@ -118,10 +118,12 @@
 _BAZEL_RUN_REMOVED_VARIABLES = ["JAVA_RUNFILES", "RUNFILES_DIR", "RUNFILES_MANIFEST_FILE", "RUNFILES_MANIFEST_ONLY", "TEST_SRCDIR"]
 
 # The `java` of the bundled runtime in the home, for each OS token. The native launcher finds the runtime at `<home>/jbr`
-# when no variable and no user file names one. On macOS it appends `Contents/Home` to the runtime.
+# when no variable and no user file names one. On macOS it appends `Contents/Home` to the runtime. `None` states a home
+# that bundles no runtime: a NetBSD launch runs the system JBR of the pkgsrc package, which the launcher finds itself.
 _RUNTIME_JAVA = {
     "darwin": "jbr/Contents/Home/bin/java",
     "linux": "jbr/bin/java",
+    "netbsd": None,
     "windows": "jbr/bin/java.exe",
 }
 
@@ -179,11 +181,11 @@
     return OUTPUT_BASE.rpartition("/")[0] + "/dev-home"
 
 def _target_os(ctx):
-    """The OS token of the target platform, as `platform_parts` spells it: `darwin`, `linux` or `windows`."""
-    for os, constraint in [("darwin", ctx.attr._macos), ("linux", ctx.attr._linux), ("windows", ctx.attr._windows)]:
+    """The OS token of the target platform, as `platform_parts` spells it: `darwin`, `linux`, `netbsd` or `windows`."""
+    for os, constraint in [("darwin", ctx.attr._macos), ("linux", ctx.attr._linux), ("netbsd", ctx.attr._netbsd), ("windows", ctx.attr._windows)]:
         if ctx.target_platform_has_constraint(constraint[platform_common.ConstraintValueInfo]):
             return os
-    fail("%s: the target platform is not macOS, Linux or Windows" % ctx.label)
+    fail("%s: the target platform is not macOS, Linux, NetBSD or Windows" % ctx.label)
 
 def _os_destination(ctx, attribute, os):
     """The destination that the `string_dict` attribute `attribute` states for the OS token `os`."""
@@ -257,8 +259,10 @@
     launcher = _os_destination(ctx, "launcher", os)
     if launcher not in placement.files or launcher not in placement.executables:
         fail("%s: the home has no executable launcher %s" % (ctx.label, launcher))
+    # A NetBSD home bundles no runtime (`None` in `_RUNTIME_JAVA`): the launcher finds the system JBR of the pkgsrc
+    # package itself, so the rule checks no runtime file of the home.
     java = _RUNTIME_JAVA[os]
-    if java not in placement.files or (not windows and java not in placement.executables):
+    if java and (java not in placement.files or (not windows and java not in placement.executables)):
         fail("%s: the home has no executable runtime %s" % (ctx.label, java))
     if ctx.attr.env_var_base_name + "_VM_OPTIONS" in ctx.attr.env:
         fail("%s: `env` states %s, which the rule owns" % (ctx.label, ctx.attr.env_var_base_name + "_VM_OPTIONS"))
@@ -420,6 +424,7 @@
         "_dev_home": attr.label(default = Label("//build/dev-dist-tools/bins/dev-home:dev-home_opt"), executable = True, cfg = "target"),
         "_linux": attr.label(default = Label("@platforms//os:linux")),
         "_macos": attr.label(default = Label("@platforms//os:macos")),
+        "_netbsd": attr.label(default = Label("@platforms//os:netbsd")),
         "_windows": attr.label(default = Label("@platforms//os:windows")),
     },
 )
