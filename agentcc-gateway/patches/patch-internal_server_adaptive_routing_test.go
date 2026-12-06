$NetBSD$

Make the shared-breaker test fail the first routed target: the provider the
request resolved now serves the first attempt, so that attempt, not the second
target, is the one whose breaker opens.
--- internal/server/adaptive_routing_test.go.orig
+++ internal/server/adaptive_routing_test.go
@@ -230,8 +230,10 @@
 
 func TestAdaptiveReloadSharesLiveCircuitBreaker(t *testing.T) {
 	var fastCalls, slowCalls atomic.Int64
-	fast := adaptiveUpstream(t, false, time.Millisecond, &fastCalls)
-	slow := adaptiveUpstream(t, true, time.Millisecond, &slowCalls)
+	// The target resolution picks first serves the first attempt and fails,
+	// opening its breaker; the failover retry then succeeds on the other target.
+	fast := adaptiveUpstream(t, true, time.Millisecond, &fastCalls)
+	slow := adaptiveUpstream(t, false, time.Millisecond, &slowCalls)
 	cfg := config.DefaultConfig()
 	cfg.Providers = map[string]config.ProviderConfig{
 		"fast": {BaseURL: fast.URL, APIFormat: "openai", Models: []string{"adaptive-sample"}},
@@ -253,12 +255,13 @@
 	if err := srv.handlers.ReloadRouting(cfg, srv.registry); err != nil {
 		t.Fatal(err)
 	}
-	// Resolution picks fast; failover's next selection tries slow, opens its
-	// breaker and succeeds on fast. The monitor must see that same open breaker.
-	if status, _ := adaptiveHTTP(t, gateway, "adaptive-sample", "synthetic-reload-probe", false); status != http.StatusOK || slowCalls.Load() == 0 {
+	// Resolution picks fast and its first attempt opens fast's breaker; the
+	// failover retry succeeds on slow. The monitor must see that same open
+	// breaker.
+	if status, _ := adaptiveHTTP(t, gateway, "adaptive-sample", "synthetic-reload-probe", false); status != http.StatusOK || fastCalls.Load() == 0 {
 		t.Fatal("expected successful failover after a synthetic upstream failure")
 	}
-	health := srv.handlers.healthMonitor.GetHealth("slow")
+	health := srv.handlers.healthMonitor.GetHealth("fast")
 	if health.Healthy || health.CircuitState != "open" {
 		t.Fatalf("health monitor diverged from live failover breaker: healthy=%v circuit=%s", health.Healthy, health.CircuitState)
 	}
@@ -266,7 +269,7 @@
 	if err := srv.handlers.ReloadRouting(cfg, srv.registry); err != nil {
 		t.Fatal(err)
 	}
-	if got := srv.handlers.healthMonitor.GetHealth("slow").CircuitState; got != "n/a" {
+	if got := srv.handlers.healthMonitor.GetHealth("fast").CircuitState; got != "n/a" {
 		t.Fatalf("disabled breaker retained stale state: %s", got)
 	}
 }
