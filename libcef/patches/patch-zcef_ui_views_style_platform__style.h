$NetBSD$

CEF reconciling patch: CEF changes on top of NetBSD-patched tree.

--- ui/views/style/platform_style.h.orig
+++ ui/views/style/platform_style.h
@@ -84,7 +84,7 @@
   // Default setting at bubble creation time for whether arrow will be adjusted
   // for bubbles going off-screen to bring more bubble area into view. Linux
   // clips bubble windows that extend outside their parent window bounds.
-  static constexpr bool kAdjustBubbleIfOffscreen = (!BUILDFLAG(IS_LINUX) && !BUILDFLAG(IS_BSD));
+  static constexpr bool kAdjustBubbleIfOffscreen = BUILDFLAG(IS_WIN);
 
   // Default focus behavior on the platform.
   static constexpr View::FocusBehavior kDefaultFocusBehavior =
