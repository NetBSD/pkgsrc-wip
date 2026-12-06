$NetBSD$

Pass the provider resolved for the request into the failover paths and pin it as
the traversal's first attempt, so the routing strategy is not consulted twice per
request (which biased round-robin and weighted traffic toward one target).
--- internal/server/handlers.go.orig
+++ internal/server/handlers.go
@@ -1617,7 +1617,7 @@
 	effectiveFailover := h.effectiveFailover(orgCfg)
 
 	if effectiveFailover != nil && effectiveFailover.IsEnabled() && h.registry.Router() != nil && h.registry.Router().HasTargets(rc.Model) {
-		h.handleNonStreamWithFailover(ctx, w, rc, effectiveFailover, orgCfg)
+		h.handleNonStreamWithFailover(ctx, w, rc, effectiveFailover, provider, orgCfg)
 		return
 	}
 
@@ -1663,7 +1663,7 @@
 	json.NewEncoder(w).Encode(rc.Response)
 }
 
-func (h *Handlers) handleNonStreamWithFailover(ctx context.Context, w http.ResponseWriter, rc *models.RequestContext, fo *routing.Failover, orgCfg *tenant.OrgConfig) {
+func (h *Handlers) handleNonStreamWithFailover(ctx context.Context, w http.ResponseWriter, rc *models.RequestContext, fo *routing.Failover, resolvedProvider providers.Provider, orgCfg *tenant.OrgConfig) {
 	originalModel := rc.Request.Model
 	registry := fo.CircuitBreakers()
 	var servingProvider providers.Provider
@@ -1681,6 +1681,9 @@
 			servingProvider = p
 			return nil
 		}
+		// Start from the provider resolved for this request so the routing
+		// strategy is not consulted twice for one request.
+		fo := h.withResolvedFirstTarget(fo, rc, resolvedProvider)
 		foResult, err := h.executeProviderFailover(ctx, rc, fo, orgCfg, func(ctx context.Context, providerID string, p providers.Provider, modelOverride string) error {
 			// Reset for this attempt.
 			rc.Provider = providerID
@@ -1839,6 +1842,9 @@
 		}
 
 		if effectiveFailover != nil && effectiveFailover.IsEnabled() && h.registry.Router() != nil && h.registry.Router().HasTargets(rc.Model) {
+			// Start from the provider resolved for this request so the routing
+			// strategy is not consulted twice for one request.
+			effectiveFailover = h.withResolvedFirstTarget(effectiveFailover, rc, provider)
 			result, err := h.executeProviderFailover(ctx, rc, effectiveFailover, orgCfg, func(callCtx context.Context, id string, p providers.Provider, modelOverride string) error {
 				rc.Provider = id
 				if modelOverride != "" {
