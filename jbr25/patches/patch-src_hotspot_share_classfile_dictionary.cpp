$NetBSD$

Companion to the dictionary.hpp patch: out-of-line definition of
Dictionary::old_if_redefining(), where InstanceKlass is a complete type
(dictionary.cpp includes oops/instanceKlass.hpp).

--- src/hotspot/share/classfile/dictionary.cpp.orig	2026-12-22 09:32:48.259577555 +0300
+++ src/hotspot/share/classfile/dictionary.cpp	2026-12-22 09:32:48.263049130 +0300
@@ -184,6 +184,10 @@
   }
 }
 
+InstanceKlass* Dictionary::old_if_redefining(InstanceKlass* k) {
+  return (k != nullptr && k->is_redefining()) ? ((InstanceKlass* )k->old_version()) : k;
+}
+
 // This routine does not lock the dictionary.
 //
 // Since readers don't hold a lock, we must make sure that system
