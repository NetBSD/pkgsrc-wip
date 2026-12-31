$NetBSD$

Add the NetBSD OS requirement marker so com.intellij.modules.os.netbsd resolves on NetBSD hosts (JCEF).

--- platform/core-api/src/com/intellij/ide/plugins/IdeaPluginOsRequirement.kt
+++ platform/core-api/src/com/intellij/ide/plugins/IdeaPluginOsRequirement.kt
@@ -26,6 +26,13 @@
   FreeBSD {
     override fun isHostOs(): Boolean = OS.CURRENT == OS.FreeBSD
   },
+  NetBSD {
+    // OS has no NetBSD member (OS.fromString maps "NetBSD" to OS.Other), so os.name is the only signal that
+    // tells NetBSD apart from the other OS.Other systems. Without this entry com.intellij.modules.os.netbsd
+    // never resolves and plugins requiring it (JCEF) stay disabled on NetBSD hosts.
+    override fun isHostOs(): Boolean =
+      OS.CURRENT == OS.Other && System.getProperty("os.name")?.lowercase()?.startsWith("netbsd") == true
+  },
   OHOS {
     override fun isHostOs(): Boolean = OS.CURRENT == OS.OHOS
   },
