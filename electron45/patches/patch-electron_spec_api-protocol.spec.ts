$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/spec/api-protocol.spec.ts.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/spec/api-protocol.spec.ts
@@ -3037,7 +3037,7 @@ describe('protocol module', () => {
       expect(relayedVsDirect, details).toBeLessThan(5);
       // Relaying should beat pumping the body through JS on the same machine
       // (about 0.5x on Linux). Only Linux has been measured so far.
-      if (process.platform === 'linux') {
+      if (process.platform === 'linux' || process.platform === 'freebsd') {
         expect(relayedVsPiped, details).toBeLessThan(0.8);
       }
     });
