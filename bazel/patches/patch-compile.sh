$NetBSD: patch-compile.sh,v 1.1 2026/11/07 00:00:00 wiz Exp $

# Pass an explicit PATH to the bootstrap build via --action_env=PATH="$PATH" so
# genrule/shell actions inherit a working search path (including /usr/pkg/bin)
# instead of the empty one inherited from a bare --action_env=PATH.

--- compile.sh.orig
+++ compile.sh
@@ -68,7 +68,7 @@
 # We set host and target platform directly because we are building for the local
 # host.
 bazel_build "src:bazel_nojdk${EXE_EXT}" \
-  --action_env=PATH \
+  --action_env=PATH="${PATH}" \
   --host_platform=@platforms//host \
   --platforms=@platforms//host \
   || fail "Could not build Bazel"
