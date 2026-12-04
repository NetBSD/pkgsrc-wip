$NetBSD$

Pass the new `proc` fact (`uname -p`) to GoPlatform so `hosts sync` recognizes NetBSD hosts.

--- internal/hostsync/target.go.orig
+++ internal/hostsync/target.go
@@ -628,7 +628,7 @@
 		return RemoteRunError("could not read the host", stderr, err)
 	}
 	f := ParseFacts(out)
-	goos, goarch, err := GoPlatform(f.Get("os"), f.Get("arch"))
+	goos, goarch, err := GoPlatform(f.Get("os"), f.Get("arch"), f.Get("proc"))
 	t.Res.OS, t.Res.Arch = goos, goarch
 	if t.Res.OS == "" {
 		t.Res.OS = strings.ToLower(f.Get("os"))
