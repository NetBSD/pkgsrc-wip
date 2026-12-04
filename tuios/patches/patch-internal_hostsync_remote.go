$NetBSD$

Support NetBSD hosts in `hosts setup` and `hosts sync`. The probe previously only read `uname -s` and `uname -m`; NetBSD reports "evbarm" from `uname -m` on both arm and arm64, so also read `uname -p` (MACHINE_ARCH) and map it in GoPlatform.

--- internal/hostsync/remote.go.orig
+++ internal/hostsync/remote.go
@@ -163,6 +163,7 @@
 	return strings.Join([]string{
 		`echo "os=$(uname -s)"`,
 		`echo "arch=$(uname -m)"`,
+		`echo "proc=$(uname -p)"`,
 		`echo "home=$HOME"`,
 		syncShaFunc,
 		`if [ "$1" = - ]; then ` + federation.FindBinaryScript() + `; else ` + syncResolveArg + `; p=$a; echo "configured=$p"; if [ -x "$p" ]; then :; else p=; fi; fi`,
@@ -342,8 +343,10 @@
 	return ver, backend
 }
 
-// GoPlatform maps `uname -s` and `uname -m` to GOOS and GOARCH.
-func GoPlatform(unameS, unameM string) (goos, goarch string, err error) {
+// GoPlatform maps `uname -s`, `uname -m` and `uname -p` to GOOS and GOARCH.
+// NetBSD names every arm board "evbarm" in uname -m, whether it is arm or
+// arm64, so the processor (uname -p, the MACHINE_ARCH) tells the two apart.
+func GoPlatform(unameS, unameM, unameP string) (goos, goarch string, err error) {
 	switch strings.ToLower(strings.TrimSpace(unameS)) {
 	case "linux":
 		goos = "linux"
@@ -351,16 +354,24 @@
 		goos = "darwin"
 	case "freebsd":
 		goos = "freebsd"
+	case "netbsd":
+		goos = "netbsd"
 	default:
-		return "", "", errfmt.Errorf("the host runs %q. tuios hosts sync supports Linux, macOS and FreeBSD hosts", unameS)
+		return "", "", errfmt.Errorf("the host runs %q. tuios hosts sync supports Linux, macOS, FreeBSD and NetBSD hosts", unameS)
 	}
-	switch strings.TrimSpace(unameM) {
+	machine := strings.TrimSpace(unameM)
+	if goos == "netbsd" && strings.EqualFold(machine, "evbarm") {
+		machine = strings.TrimSpace(unameP)
+	}
+	switch machine {
 	case "x86_64", "amd64":
 		goarch = "amd64"
-	case "aarch64", "arm64":
+	case "aarch64", "arm64", "evbarm64":
 		goarch = "arm64"
 	case "i386", "i686":
 		goarch = "386"
+	case "arm", "earmv4", "earmv5", "earmv5hf", "earmv6", "earmv6hf", "earmv7", "earmv7hf":
+		goarch = "arm"
 	case "riscv64":
 		goarch = "riscv64"
 	default:
