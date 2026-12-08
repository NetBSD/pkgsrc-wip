$NetBSD$

Install langref.html and build.html into correct path.

--- build.zig.orig	2026-12-07 17:36:08.000000000 +0000
+++ build.zig
@@ -53,8 +53,8 @@ pub fn build(b: *std.Build) !void {
 
     const langref_file = try generateLangRef(b, doctest_exe, "doc/langref");
     const build_docs_file = try generateLangRef(b, doctest_exe, "doc/build");
-    const install_langref = b.addInstallFileWithDir(langref_file, .prefix, "doc/langref.html");
-    const install_build_docs = b.addInstallFileWithDir(build_docs_file, .prefix, "doc/build.html");
+    const install_langref = b.addInstallFileWithDir(langref_file, .prefix, "share/doc/zig/langref.html");
+    const install_build_docs = b.addInstallFileWithDir(build_docs_file, .prefix, "share/doc/zig/build.html");
     const check_langref = superHtmlCheck(b, langref_file);
     const check_build_docs = superHtmlCheck(b, build_docs_file);
     if (enable_superhtml) {
