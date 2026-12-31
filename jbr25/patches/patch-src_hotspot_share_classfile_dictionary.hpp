$NetBSD$

JBR 25.0.2's new DCEVM helper old_if_redefining() was defined
inline in the header and dereferences InstanceKlass, which dictionary.hpp
only forward-declares; translation units that include dictionary.hpp
before instanceKlass.hpp (jvmtiGetLoadedClasses.cpp, vmClasses.cpp) fail
to compile with "invalid use of incomplete type class InstanceKlass".
Move the definition out-of-line to dictionary.cpp (companion patch),
keeping the declaration here.

--- src/hotspot/share/classfile/dictionary.hpp.orig	2026-12-22 09:32:48.232018257 +0300
+++ src/hotspot/share/classfile/dictionary.hpp	2026-12-22 09:32:48.235495262 +0300
@@ -82,9 +82,7 @@
   void rollback_redefinition();
 private:
   // (DCEVM) return old class if redefining in AllowEnhancedClassRedefinition, otherwise return "k"
-  static InstanceKlass* old_if_redefining(InstanceKlass* k) {
-    return (k != nullptr && k->is_redefining()) ? ((InstanceKlass* )k->old_version()) : k;
-  }
+  static InstanceKlass* old_if_redefining(InstanceKlass* k);
 };
 
 #endif // SHARE_CLASSFILE_DICTIONARY_HPP
