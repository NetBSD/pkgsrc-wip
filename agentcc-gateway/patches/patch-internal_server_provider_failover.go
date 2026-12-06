$NetBSD$

Add withResolvedFirstTarget to build the traversal's first-attempt target from
the provider resolveProvider already chose. A provider that does not route the
model (a model map or conditional route match) is left to normal selection.
--- internal/server/provider_failover.go.orig
+++ internal/server/provider_failover.go
@@ -94,3 +94,24 @@
 	}
 	return scoped.Execute(ctx, rc.Model, invoke)
 }
+
+// withResolvedFirstTarget pins the provider the request already resolved as the
+// failover traversal's first attempt. resolveProvider consults the routing
+// strategy, so letting the traversal select again advanced round-robin and
+// weighted counters twice per request and skewed traffic toward one target.
+// A provider that does not route this model (a model map or conditional route
+// match) is left to normal selection.
+func (h *Handlers) withResolvedFirstTarget(fo *routing.Failover, rc *models.RequestContext, resolved providers.Provider) *routing.Failover {
+	router := h.registry.Router()
+	if resolved == nil || router == nil || !router.HasTarget(rc.Model, resolved.ID()) {
+		return fo
+	}
+	return fo.WithFirstTarget(&routing.RoutingResult{
+		Target: routing.RoutingTarget{
+			ProviderID:    resolved.ID(),
+			ModelOverride: rc.Request.Model,
+			Healthy:       true,
+		},
+		StrategyName: router.Strategy(),
+	})
+}
