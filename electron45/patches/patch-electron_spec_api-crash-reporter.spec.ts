$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/spec/api-crash-reporter.spec.ts.orig	2026-12-18 01:47:37.000000000 +0000
+++ electron/spec/api-crash-reporter.spec.ts
@@ -208,7 +208,7 @@ ifdescribe(!process.mas && !process.env.
     // Crashpad's handler sits in front of Node's in a Linux node child,
     // so a caught trap must neither be reported
     // nor stop later crashes from being reported.
-    ifit(process.platform === 'linux')('when a node process crashes after catching WebAssembly traps', async () => {
+    ifit(process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd')('when a node process crashes after catching WebAssembly traps', async () => {
       const { port, waitForCrash } = await startServer();
       runCrashApp('node-wasm-trap', port);
       // Without the first-chance handler, crashpad dumps the first caught trap
@@ -220,7 +220,7 @@ ifdescribe(!process.mas && !process.env.
 
     // Ensures that passing in crashpadHandlerPID flag for Linx child processes
     // does not affect child process args.
-    ifit(process.platform === 'linux')('ensure linux child process args are not modified', async () => {
+    ifit(process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd')('ensure linux child process args are not modified', async () => {
       const { port, waitForCrash } = await startServer();
       let exitCode: number | null = null;
       const appPath = path.join(import.meta.dirname, 'fixtures', 'apps', 'crash');
@@ -696,7 +696,7 @@ ifdescribe(!process.mas && !process.env.
     }
 
     const processList =
-      process.platform === 'linux'
+      process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd'
         ? ['main', 'renderer', 'sandboxed-renderer']
         : ['main', 'renderer', 'sandboxed-renderer', 'node'];
     for (const crashingProcess of processList) {
@@ -713,7 +713,7 @@ ifdescribe(!process.mas && !process.env.
             return app.getPath('crashDumps');
           });
           let reportsDir = crashesDir;
-          if (process.platform === 'darwin' || process.platform === 'linux') {
+          if (process.platform === 'darwin' || process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd') {
             reportsDir = path.join(crashesDir, 'completed');
           } else if (process.platform === 'win32') {
             reportsDir = path.join(crashesDir, 'reports');
@@ -741,7 +741,7 @@ ifdescribe(!process.mas && !process.env.
           expect(remoteCrashesDir).toBe(crashesDir);
 
           let reportsDir = crashesDir;
-          if (process.platform === 'darwin' || process.platform === 'linux') {
+          if (process.platform === 'darwin' || process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd') {
             reportsDir = path.join(crashesDir, 'completed');
           } else if (process.platform === 'win32') {
             reportsDir = path.join(crashesDir, 'reports');
