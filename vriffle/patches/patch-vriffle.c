$NetBSD$

Fix build on non-Linux.
Avoid problem with NetBSD's math.h.

--- vriffle.c.orig	2026-12-06 00:55:33.000000000 +0000
+++ vriffle.c
@@ -42,9 +42,13 @@
 #include <errno.h>
 #include <immintrin.h>
 #include <limits.h>
+#ifdef __linux__
 #include <linux/perf_event.h>
+#endif
 #include <locale.h>
+#define exception _exception
 #include <math.h>
+#undef exception
 #include <stddef.h>
 #include <stdint.h>
 #include <stdio.h>
@@ -198,6 +202,7 @@ static void count_cycles(void)
  * kernel may not allow it (perf_event_paranoid above 2); then times must do. */
 static void count_cycles(void)
 {
+#ifdef __linux__
     struct perf_event_attr a = {
         .type = PERF_TYPE_HARDWARE,
         .size = sizeof a,
@@ -211,6 +216,7 @@ static void count_cycles(void)
     if (cycle_counter < 0) {
         perror("vriffle: can't count cycles, so times are in ms; perf_event_open");
     }
+#endif
 }
 
 /* Cycles counted so far, or 0 if they aren't. With more events than the
@@ -478,8 +484,8 @@ static void open_fonts(void)
     FT_Library ft;
     FT_Fixed a;
 
-    if (!path) path = "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf";
-    if (!italic) italic = "/usr/share/fonts/truetype/dejavu/DejaVuSerif-Italic.ttf";
+    if (!path) path = "/usr/pkg/share/fonts/X11/TTF/DejaVuSerif.ttf";
+    if (!italic) italic = "/usr/pkg/share/fonts/X11/TTF/DejaVuSerif-Italic.ttf";
     ft_check(FT_Init_FreeType(&ft), "FT_Init_FreeType");
     ft_check(FT_New_Face(ft, path, 0, &faces[0]), path);
     if (FT_New_Face(ft, italic, 0, &faces[1])) {
@@ -3077,7 +3083,7 @@ int main(int argc, char **argv)
     if (argc == 3) {
         load_patterns(argv[2], 0);
     } else if (!load_patterns("hyphen.tex", 1)
-               && !load_patterns("/usr/share/texlive/texmf-dist/tex/generic/hyphen/hyphen.tex",
+               && !load_patterns("/usr/pkg/share/texmf-dist/tex/generic/hyphen/hyphen.tex",
                                  1)) {
         fprintf(stderr, "vriffle: no hyphen.tex here or in TeX Live: not hyphenating\n");
     }
