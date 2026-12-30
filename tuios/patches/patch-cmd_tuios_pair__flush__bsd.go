$NetBSD$

Add netbsd to the build tag, it has the same TIOCFLUSH ioctl as the other BSDs.
Without it the build fails with "undefined: dropTypedInput".

--- cmd/tuios/pair_flush_bsd.go.orig
+++ cmd/tuios/pair_flush_bsd.go
@@ -1,4 +1,4 @@
-//go:build darwin || freebsd || openbsd
+//go:build darwin || freebsd || netbsd || openbsd
 
 package main
 
