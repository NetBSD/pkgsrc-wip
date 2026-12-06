$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/spec/api-web-contents.spec.ts.orig	2026-12-03 08:07:13.000000000 +0000
+++ electron/spec/api-web-contents.spec.ts
@@ -1649,7 +1649,7 @@ describe('webContents module', { retry: 
     // back to OpenFolder() which does a blocking DirectoryExists() on the UI
     // thread (pre-existing behavior). Workspace-gating is covered by the test
     // above.
-    ifit(process.platform !== 'linux')(
+    ifit(process.platform !== 'linux' && process.platform !== 'freebsd' && process.platform !== 'netbsd')(
       'reveals paths under a registered workspace folder without executing them',
       // Opens a real Finder/Explorer window, which takes focus and stays open.
       { tags: ['serial'] },
@@ -1675,7 +1675,7 @@ describe('webContents module', { retry: 
   // xdg-desktop-portal FileChooser that script/dbus_mock.py hosts on the fake
   // session bus.
   ifdescribe(
-    process.platform === 'linux' &&
+    (process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd') &&
       process.arch !== 'ia32' &&
       !process.arch.startsWith('arm') &&
       !!process.env.DBUS_SESSION_BUS_ADDRESS
@@ -5830,7 +5830,7 @@ describe('webContents module', { retry: 
     });
 
     // TODO(codebytere): OOPIF printing is disabled on Linux at the moment due to crashes.
-    ifit(process.platform !== 'linux')('can print cross-origin iframes', async () => {
+    ifit(process.platform !== 'linux' && process.platform !== 'freebsd' && process.platform !== 'netbsd')('can print cross-origin iframes', async () => {
       server = http.createServer((_, res) => {
         res.writeHead(200);
         res.end(`
