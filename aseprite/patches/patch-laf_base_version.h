$NetBSD$

<sys/types.h> defines major() and minor() as function-like macros
for device numbers, interacting badly with base::Version major()/minor().

--- laf/base/version.h.orig
+++ laf/base/version.h
@@ -12,6 +12,13 @@
 #include <string>
 #include <vector>
 
+#ifdef major
+#undef major
+#endif
+#ifdef minor
+#undef minor
+#endif
+
 namespace base {
 
 class Version {
