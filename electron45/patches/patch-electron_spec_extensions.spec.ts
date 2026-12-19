$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/spec/extensions.spec.ts.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/spec/extensions.spec.ts
@@ -113,7 +113,7 @@ describe('chrome extensions', { retry: 0
   // On Linux, using this API scans mounted devices. A device with no identifying
   // udev properties, as seen on CI, fails DCHECK(!unique_id.empty()) in
   // storage_monitor::StorageInfo::MakeDeviceId().
-  ifdescribe(process.platform !== 'linux')('chrome.system.storage', () => {
+  ifdescribe(process.platform !== 'linux' && process.platform !== 'freebsd')('chrome.system.storage', () => {
     let w: BrowserWindow;
 
     beforeEach(async () => {
