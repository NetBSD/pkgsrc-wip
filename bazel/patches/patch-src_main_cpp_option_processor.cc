$NetBSD$

# Stringize BAZEL_SYSTEM_BAZELRC_PATH at its use site so the build can pass it
# on the compiler command line as an unquoted path (mirroring NETBSD_JAVABASE in
# blaze_util_bsd.cc) rather than a quoted C string; the Makefile supplies
# -DBAZEL_SYSTEM_BAZELRC_PATH=${PREFIX}/etc/bazel.bazelrc and patch-src_main_cpp_BUILD
# drops the hardcoded posix copt, so Bazel reads its system bazelrc from the pkgsrc
# prefix etc dir. When no value is supplied it defaults to /dev/null.

--- src/main/cpp/option_processor.cc.orig
+++ src/main/cpp/option_processor.cc
@@ -48,6 +48,21 @@
 #include <windows.h>
 #endif
 
+// BAZEL_SYSTEM_BAZELRC_PATH is supplied on the compiler command line: already a
+// quoted C string on Windows, otherwise unquoted (so no quotes have to survive
+// shell/Makefile escaping) and stringized here, as NETBSD_JAVABASE is in
+// blaze_util_bsd.cc. When absent, default to /dev/null to void the system rc.
+#ifdef _WIN32
+#define BAZEL_SYSTEM_BAZELRC_PATH_STR BAZEL_SYSTEM_BAZELRC_PATH
+#else
+#ifndef BAZEL_SYSTEM_BAZELRC_PATH
+#define BAZEL_SYSTEM_BAZELRC_PATH /dev/null
+#endif
+#define _BLAZE_STR_(x) #x
+#define _BLAZE_STR(x) _BLAZE_STR_(x)
+#define BAZEL_SYSTEM_BAZELRC_PATH_STR _BLAZE_STR(BAZEL_SYSTEM_BAZELRC_PATH)
+#endif
+
 namespace blaze {
 
 using std::set;
@@ -62,7 +77,7 @@
     : workspace_layout_(workspace_layout),
       startup_options_(std::move(default_startup_options)),
       parse_options_called_(false),
-      system_bazelrc_path_(BAZEL_SYSTEM_BAZELRC_PATH) {}
+      system_bazelrc_path_(BAZEL_SYSTEM_BAZELRC_PATH_STR) {}
 
 OptionProcessor::OptionProcessor(
     const WorkspaceLayout* workspace_layout,
