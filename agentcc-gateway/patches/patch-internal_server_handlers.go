$NetBSD$

Pass the provider resolved for the request into the failover paths and pin it as
the traversal's first attempt, so the routing strategy is not consulted twice per
request (which biased round-robin and weighted traffic toward one target).

--- internal/server/handlers.go.orig
+++ internal/server/handlers.go
@@ -1662,7 +1662,7 @@
 	rc.FallbackCandidates = h.fallbackCandidates(rc)
 
 	if effectiveFailover != nil && effectiveFailover.IsEnabled() && h.registry.Router() != nil && h.registry.Router().HasTargets(rc.Model) {
-		h.handleNonStreamWithFailover(ctx, w, rc, effectiveFailover, orgCfg)
+		h.handleNonStreamWithFailover(ctx, w, rc, effectiveFailover, provider, orgCfg)
 		return
 	}
 
@@ -1720,7 +1720,7 @@
 	json.NewEncoder(w).Encode(rc.Response)
 }
 
-func (h *Handlers) handleNonStreamWithFailover(ctx context.Context, w http.ResponseWriter, rc *models.RequestContext, fo *routing.Failover, orgCfg *tenant.OrgConfig) {
+func (h *Handlers) handleNonStreamWithFailover(ctx context.Context, w http.ResponseWriter, rc *models.RequestContext, fo *routing.Failover, resolvedProvider providers.Provider, orgCfg *tenant.OrgConfig) {
 	originalModel := rc.Request.Model
 	boundFallback := rc.FallbackModel
 	registry := fo.CircuitBreakers()
@@ -1746,6 +1746,9 @@
 				return h.callProvider(ctx, registry, rc, p, func() error { return call(ctx, p) })
 			})
 		}
+		// Start from the provider resolved for this request so the routing
+		// strategy is not consulted twice for one request.
+		fo := h.withResolvedFirstTarget(fo, rc, resolvedProvider)
 		foResult, err := h.executeProviderFailover(ctx, rc, fo, orgCfg, func(ctx context.Context, providerID string, p providers.Provider, modelOverride string) error {
 			// Reset for this attempt.
 			rc.Provider = providerID
@@ -1915,6 +1918,9 @@
 		}
 
 		if effectiveFailover != nil && effectiveFailover.IsEnabled() && h.registry.Router() != nil && h.registry.Router().HasTargets(rc.Model) {
+			// Start from the provider resolved for this request so the routing
+			// strategy is not consulted twice for one request.
+			effectiveFailover = h.withResolvedFirstTarget(effectiveFailover, rc, provider)
 			result, err := h.executeProviderFailover(ctx, rc, effectiveFailover, orgCfg, func(callCtx context.Context, id string, p providers.Provider, modelOverride string) error {
 				rc.Provider = id
 				if modelOverride != "" {
