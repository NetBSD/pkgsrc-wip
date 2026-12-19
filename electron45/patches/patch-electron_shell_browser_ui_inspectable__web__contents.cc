$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- electron/shell/browser/ui/inspectable_web_contents.cc.orig	2026-12-09 04:21:13.000000000 +0000
+++ electron/shell/browser/ui/inspectable_web_contents.cc
@@ -476,7 +476,7 @@ void InspectableWebContents::ShowDevTool
         dock_state_ = "right";
       }
     }
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
     auto* api_web_contents = api::WebContents::From(GetWebContents());
     if (api_web_contents) {
       auto* win =
