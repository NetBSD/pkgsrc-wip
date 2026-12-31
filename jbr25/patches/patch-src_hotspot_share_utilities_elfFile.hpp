$NetBSD$

Use the real ElfFile::specifies_noexecstack() implementation from
os/bsd/decoder_bsd.cpp (vendored from jdk25u) on *BSD: the NOT_LINUX
inline stub collided with the out-of-line definition there. Same
NOT_NOEXECSTACK macro approach as lang/openjdk25 (jdk25u).

--- src/hotspot/share/utilities/elfFile.hpp.orig
+++ src/hotspot/share/utilities/elfFile.hpp
@@ -73,6 +73,12 @@
 #include "utilities/checkedCast.hpp"
 #include "utilities/decoder.hpp"
 
+#if defined(LINUX) || (defined(BSD) && !defined(__APPLE__))
+#define NOT_NOEXECSTACK(code)
+#else
+#define NOT_NOEXECSTACK(code) code
+#endif
+
 #ifdef ASSERT
 // Helper macros to print different log levels during DWARF parsing
 #define DWARF_LOG_SUMMARY(format, ...) DWARF_LOG_WITH_LEVEL(1, format, ##__VA_ARGS__) // Same level as error logging
@@ -197,7 +203,7 @@
   // Returns false if the elf file requires an executable stack, the stack flag
   // is not set at all, or if the file can not be read.
   // On systems other than linux it always returns false.
-  static bool specifies_noexecstack(const char* filepath) NOT_LINUX({ return false; });
+  static bool specifies_noexecstack(const char* filepath) NOT_NOEXECSTACK({ return false; });
 
   bool get_source_info(uint32_t offset_in_library, char* filename, size_t filename_len, int* line, bool is_pc_after_call);
 
