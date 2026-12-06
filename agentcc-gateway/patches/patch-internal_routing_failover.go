$NetBSD$

Fix routing bias when failover is enabled. resolveProvider already runs the
routing strategy for the request, so the failover traversal selecting again
advanced counter-based strategies (round-robin, and adaptive while it is still
learning) twice per request, pinning traffic to one target with two targets.
Add WithFirstTarget so the request's already resolved target serves the first
attempt and only later attempts, which must skip tried providers, select from
the router. Weighted draws twice either way; its distribution was not skewed.
--- internal/routing/failover.go.orig
+++ internal/routing/failover.go
@@ -24,6 +24,10 @@
 	useCircuitBreaker func(string) bool
 	independentHealth func(string) bool
 	admit             func(context.Context, string) (*ProbeLease, error)
+	// firstTarget is the target the request was already resolved to. Using it
+	// for the first attempt keeps the routing strategy from selecting (and
+	// advancing its counter) twice for the same request.
+	firstTarget *RoutingResult
 	// orgBreakers holds BYOK breakers keyed by (org, provider). breakerScope is
 	// the org a request-scoped copy records into; empty means no org breaker.
 	orgBreakers  *ScopedCircuitBreakerRegistry
@@ -129,6 +133,17 @@
 	return &scoped
 }
 
+// WithFirstTarget starts the traversal from a target the request already
+// resolved instead of selecting again from the router. resolveProvider runs the
+// routing strategy once per request, so selecting here as well advanced
+// round-robin and weighted counters twice and skewed traffic toward one target.
+// Later attempts still select from the router, excluding providers already tried.
+func (f *Failover) WithFirstTarget(target *RoutingResult) *Failover {
+	scoped := *f
+	scoped.firstTarget = target
+	return &scoped
+}
+
 // IsEnabled returns true if failover is enabled and a router is available.
 func (f *Failover) IsEnabled() bool {
 	return f != nil && f.cfg.Enabled && f.router != nil
@@ -177,6 +192,7 @@
 	var exclusionErr error
 	var circuitRefused bool
 	var originalProvider string
+	firstTarget := f.firstTarget
 	independent := f.independentHealth
 	if f.admit == nil && f.breakerScope != "" && f.useCircuitBreaker != nil {
 		// A routing-owned traversal uses its own credential filter. A server
@@ -194,8 +210,15 @@
 			}
 			return nil, nil, err
 		}
-		// Select a target, excluding already-tried providers.
-		result, err := f.router.SelectForScope(model, excluded, false, independent)
+		// Select a target, excluding already-tried providers. The first attempt
+		// reuses the target the request already resolved, if one was supplied.
+		var result *RoutingResult
+		var err error
+		if firstTarget != nil && len(excluded) == 0 {
+			result, firstTarget = firstTarget, nil
+		} else {
+			result, err = f.router.SelectForScope(model, excluded, false, independent)
+		}
 		if err != nil {
 			if lastErr != nil {
 				return nil, nil, lastErr // Return the actual provider error, not "no targets"
