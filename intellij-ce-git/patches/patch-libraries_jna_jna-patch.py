$NetBSD$

The jar-merge script of the NetBSD jna jar genrule (see patch-libraries_jna_BUILD.bazel).

--- /dev/null	2026-12-23 09:20:23.961019686 +0300
+++ libraries/jna/jna-patch.py
@@ -0,0 +1,41 @@
+# NetBSD port: add the NetBSD jnidispatch entry to the maven jna jar.
+#
+# The dev-dist packer selects the native source of a content module jar by the jar file name
+# (natives.rs native_source_index, via nativelib::lib_name_from_file), so the NetBSD native has
+# to live inside the jar named jna-*.jar - the maven jar has no NetBSD entry. This script copies
+# every entry of the maven jar and appends the NetBSD jnidispatch the package builds from the JNA
+# source (staged by the pkgsrc Makefile as libraries/jna/netbsd/libjnidispatch.so) under its
+# JNA platform path. Entry order, timestamps and compression are preserved, so the output is
+# deterministic for a given input set.
+#
+# Usage: python3 jna-patch.py <maven-jna.jar> <libjnidispatch.so> <output.jar>
+
+import sys
+import zipfile
+
+ENTRY = "com/sun/jna/netbsd-x86-64/libjnidispatch.so"
+
+
+def main():
+    if len(sys.argv) != 4:
+        sys.exit("usage: jna-patch.py <maven-jna.jar> <libjnidispatch.so> <output.jar>")
+    src_jar, native_so, out_jar = sys.argv[1:4]
+    with open(native_so, "rb") as f:
+        native_data = f.read()
+    with zipfile.ZipFile(src_jar) as zin, zipfile.ZipFile(out_jar, "w") as zout:
+        for item in zin.infolist():
+            info = zipfile.ZipInfo(item.filename, date_time=item.date_time)
+            info.compress_type = item.compress_type
+            info.external_attr = item.external_attr
+            info.internal_attr = item.internal_attr
+            info.create_system = item.create_system
+            zout.writestr(info, zin.read(item.filename))
+        info = zipfile.ZipInfo(ENTRY, date_time=(1980, 1, 1, 0, 0, 0))
+        info.compress_type = zipfile.ZIP_DEFLATED
+        info.create_system = 3
+        info.external_attr = 0o100644 << 16
+        zout.writestr(info, native_data)
+
+
+if __name__ == "__main__":
+    main()
\ No newline at end of file
