$NetBSD$

Pass the new `proc` fact (`uname -p`) to GoPlatform so `hosts setup` recognizes NetBSD hosts.

--- internal/hostsetup/probe.go.orig
+++ internal/hostsetup/probe.go
@@ -13,8 +13,8 @@
 // there. Every string in it came from that machine, so it is cleaned before
 // it is kept, and it is shown as data, never run.
 type Probe struct {
-	// OS and Arch are GOOS and GOARCH. Uname is what uname -s and -m said,
-	// for a machine tuios does not ship for.
+	// OS and Arch are GOOS and GOARCH. Uname is what uname -s, -m and -p
+	// said, for a machine tuios does not ship for.
 	OS    string `json:"os"`
 	Arch  string `json:"arch"`
 	Uname string `json:"uname,omitempty"`
@@ -120,7 +120,7 @@
 		ServiceInstalled: f.Get("svc") == "installed",
 		System:           cmp.Or(f.Get("pretty"), f.Get("macos")),
 	}
-	p.OS, p.Arch, _ = hostsync.GoPlatform(f.Get("os"), f.Get("arch"))
+	p.OS, p.Arch, _ = hostsync.GoPlatform(f.Get("os"), f.Get("arch"), f.Get("proc"))
 	p.TuiosVersion, _ = hostsync.ParseVersionLine(f.Get("ver"))
 	p.System = cmp.Or(p.System, p.Uname)
 	for _, path := range f["have"] {
