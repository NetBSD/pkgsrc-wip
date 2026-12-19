$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/spec/api-session.spec.ts.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/spec/api-session.spec.ts
@@ -1896,7 +1896,7 @@ describe('session module', { retry: 0 },
     // hosts on the fake session bus. The mock answers with the path queued
     // through QueueResponse, or cancels when nothing is queued.
     ifdescribe(
-      process.platform === 'linux' &&
+      (process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd') &&
         process.arch !== 'ia32' &&
         !process.arch.startsWith('arm') &&
         !!process.env.DBUS_SESSION_BUS_ADDRESS
