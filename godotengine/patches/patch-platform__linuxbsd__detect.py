$NetBSD$

headers, rpath, and SPIRV-Tools libs for system glslang


--- platform/linuxbsd/detect.py
+++ platform/linuxbsd/detect.py
@@ -441,6 +441,16 @@
     if env["use_sowrap"]:
         env.Prepend(CPPPATH=["#thirdparty/linuxbsd_headers"])
 
+    # pkgsrc input-headers: wrappers live at include/linux/*.h (parent of linux/).
+    # Use -idirafter so bundled thirdparty headers (e.g. ALSA) stay preferred.
+    if os.path.isdir("@PREFIX@/include/linux"):
+        env.Append(CCFLAGS=["-idirafter", "@PREFIX@/include"])
+
+    # pkgsrc shared libraries: bake rpath so the binary finds them without LD_LIBRARY_PATH.
+    if os.path.isdir("@PREFIX@/lib"):
+        env.Append(LIBPATH=["@PREFIX@/lib"])
+        env.Append(LINKFLAGS=["-Wl,-rpath,@PREFIX@/lib"])
+
     env.Append(
         CPPDEFINES=[
             "LINUXBSD_ENABLED",
@@ -542,7 +552,8 @@
             env.ParseConfig("pkg-config vulkan --cflags --libs")
         if not env["builtin_glslang"]:
             # No pkgconfig file so far, hardcode expected lib name.
-            env.Append(LIBS=["glslang", "SPIRV", "glslang-default-resource-limits"])
+            # pkgsrc glslang is built against external SPIRV-Tools, link it too.
+            env.Append(LIBS=["glslang", "SPIRV", "glslang-default-resource-limits", "SPIRV-Tools-opt", "SPIRV-Tools"])
 
     if env["opengl3"]:
         env.Append(CPPDEFINES=["GLES3_ENABLED"])
