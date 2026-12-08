$NetBSD$

--- go.mod.orig	2026-12-01 19:13:57.000000000 +0000
+++ go.mod
@@ -28,6 +28,7 @@ require (
 	github.com/BurntSushi/toml v1.4.0 // indirect
 	github.com/chavacava/garif v0.1.0 // indirect
 	github.com/coreos/go-semver v0.3.1 // indirect
+	github.com/creack/goselect v0.1.2 // indirect
 	github.com/docker/libtrust v0.0.0-20160708172513-aabc10ec26b7 // indirect
 	github.com/fatih/color v1.17.0 // indirect
 	github.com/fatih/structtag v1.2.0 // indirect
@@ -60,3 +61,5 @@ tool (
 	go.bytecodealliance.org/cmd/wit-bindgen-go
 	golang.org/x/tools/cmd/deadcode
 )
+
+replace go.bug.st/serial => github.com/tnn2/go-serial v0.0.0-20240808132751-d345e1ef8d6d
