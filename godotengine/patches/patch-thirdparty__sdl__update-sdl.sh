$NetBSD$

yes, netbsd here too


--- thirdparty/sdl/update-sdl.sh
+++ thirdparty/sdl/update-sdl.sh
@@ -78,7 +78,7 @@
 
 mkdir -p $target/hidapi
 cp -v hidapi/{*.{c,h},AUTHORS.txt,LICENSE.txt,LICENSE-bsd.txt,VERSION} $target/hidapi
-for dir in hidapi linux mac windows; do
+for dir in hidapi linux mac netbsd windows; do
   mkdir $target/hidapi/$dir
   cp -v hidapi/$dir/*.{c,h} $target/hidapi/$dir
 done
