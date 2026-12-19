$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/spec/desktop-name.spec.ts.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/spec/desktop-name.spec.ts
@@ -6,7 +6,7 @@ import { ifdescribe } from './lib/spec-h
 
 const { defaultDesktopName } = process._linkedBinding('electron_browser_app');
 
-ifdescribe(process.platform === 'linux')('defaultDesktopName', () => {
+ifdescribe(process.platform === 'linux' || process.platform === 'freebsd' || process.platform === 'netbsd')('defaultDesktopName', () => {
   it("derives an appropriate .desktop name from the app's human readable name", () => {
     const fallback = `${path.basename(process.execPath)}.desktop`;
     const cases: Array<[string | undefined, string]> = [
