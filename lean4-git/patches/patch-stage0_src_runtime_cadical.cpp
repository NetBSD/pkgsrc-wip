$NetBSD$

CaDiCaL 3.1 removed Solver::reset_constraint() and made
reset_assumptions() reset both the assumptions and the constraint.
Use it when building against 3.1 or later, keep the old call otherwise.

--- stage0/src/runtime/cadical.cpp.orig
+++ stage0/src/runtime/cadical.cpp
@@ -167,7 +167,13 @@
 
 /* Solver.resetConstraint (s : @& Solver) : BaseIO Unit */
 extern "C" LEAN_EXPORT lean_obj_res lean_cadical_solver_reset_constraint(b_lean_obj_arg s) {
+#if defined(CADICAL_MAJOR) && (CADICAL_MAJOR > 3 || (CADICAL_MAJOR == 3 && CADICAL_MINOR >= 1))
+    // CaDiCaL 3.1 removed reset_constraint() and made reset_assumptions()
+    // reset both the assumptions and the constraint.
+    to_solver(s)->reset_assumptions();
+#else
     to_solver(s)->reset_constraint();
+#endif
     return unit();
 }
 
