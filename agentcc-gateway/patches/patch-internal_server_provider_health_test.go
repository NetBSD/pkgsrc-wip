$NetBSD$

Fail the first routed target so the failover retry still runs: the provider the
request resolved now serves the first attempt instead of the router selecting a
different one, so the failing upstream has to be the first target.

--- internal/server/provider_health_test.go.orig
+++ internal/server/provider_health_test.go
@@ -227,8 +227,10 @@
 
 func TestAdaptiveHealthRecordsEachFailoverAttempt(t *testing.T) {
 	var fastCalls, slowCalls atomic.Int64
-	fast := adaptiveUpstream(t, false, time.Millisecond, &fastCalls)
-	slow := adaptiveUpstream(t, true, time.Millisecond, &slowCalls)
+	// The provider resolved for the request serves the first attempt, so the
+	// first routed target must be the one that fails for failover to run.
+	fast := adaptiveUpstream(t, true, time.Millisecond, &fastCalls)
+	slow := adaptiveUpstream(t, false, time.Millisecond, &slowCalls)
 	cfg := config.DefaultConfig()
 	cfg.Providers = map[string]config.ProviderConfig{
 		"fast": {BaseURL: fast.URL, APIFormat: "openai", Models: []string{"adaptive-sample"}},
@@ -244,7 +246,7 @@
 	for _, id := range []string{"fast", "slow"} {
 		health := srv.handlers.healthMonitor.GetHealth(id)
 		wantErrors := int64(0)
-		if id == "slow" {
+		if id == "fast" {
 			wantErrors = 1
 		}
 		if health.RequestCount != 1 || health.ErrorCount != wantErrors {
