$NetBSD$

CEF reconciling patch: CEF changes on top of NetBSD-patched tree.

--- chrome/common/chrome_paths.cc.orig
+++ chrome/common/chrome_paths.cc
@@ -52,9 +52,9 @@
 // /usr/share seems like a good choice, see: http://www.pathname.com/fhs/
 const base::FilePath::CharType kFilepathSinglePrefExtensions[] =
 #if BUILDFLAG(GOOGLE_CHROME_BRANDING)
-    FILE_PATH_LITERAL("@PREFIX@/share/chromium/extensions");
+    FILE_PATH_LITERAL("@PREFIX@/share/cef/extensions");
 #else
-    FILE_PATH_LITERAL("@PREFIX@/share/chromium/extensions");
+    FILE_PATH_LITERAL("@PREFIX@/share/cef/extensions");
 #endif  // BUILDFLAG(GOOGLE_CHROME_BRANDING)
 
 #endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
@@ -405,7 +405,8 @@
       break;
     }
 #endif
-#if BUILDFLAG(IS_POSIX) && !BUILDFLAG(IS_MAC)
+#if BUILDFLAG(IS_POSIX) && !BUILDFLAG(IS_MAC) && \
+    !BUILDFLAG(ENABLE_CEF)
     case chrome::DIR_POLICY_FILES: {
       cur = base::FilePath(policy::kPolicyPath);
       break;
@@ -479,7 +480,7 @@
           FILE_PATH_LITERAL("/etc/opt/chrome/native-messaging-hosts"));
 #elif BUILDFLAG(IS_FREEBSD) || BUILDFLAG(IS_NETBSD)
       cur = base::FilePath(FILE_PATH_LITERAL(
-          "@PREFIX@/etc/chromium/native-messaging-hosts"));
+          "@PREFIX@/etc/cef/native-messaging-hosts"));
 #elif BUILDFLAG(GOOGLE_CHROME_FOR_TESTING_BRANDING)
       cur = base::FilePath(FILE_PATH_LITERAL(
           "/etc/opt/chrome_for_testing/native-messaging-hosts"));
