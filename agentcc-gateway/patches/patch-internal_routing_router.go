$NetBSD$

Add Router.HasTarget so the server can tell whether the provider it resolved is
a routing target for the request's model before pinning it as the failover
traversal's first attempt.
--- internal/routing/router.go.orig
+++ internal/routing/router.go
@@ -225,6 +225,18 @@
 	return r.SelectForScope(model, exclude, false, nil)
 }
 
+// HasTarget reports whether providerID routes the given model.
+func (r *Router) HasTarget(model, providerID string) bool {
+	r.mu.RLock()
+	defer r.mu.RUnlock()
+	for _, target := range r.modelTargets[model] {
+		if target.ProviderID == providerID {
+			return true
+		}
+	}
+	return false
+}
+
 // TargetCount returns the number of routing targets for a model.
 func (r *Router) TargetCount(model string) int {
 	r.mu.RLock()
