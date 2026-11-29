$NetBSD$

--- src/modules/battery/e_mod_main.c.orig	2026-10-31 11:27:41.000000000 +0000
+++ src/modules/battery/e_mod_main.c
@@ -1349,7 +1349,7 @@ e_modapi_init(E_Module *m)
    E_CONFIG_VAL(D, T, suspend_method, INT);
    E_CONFIG_VAL(D, T, desktop_notifications, INT);
    E_CONFIG_LIST(D, T, battery_configs, conf_battery_edd);
-#if defined HAVE_EEZE || defined(__OpenBSD__)
+#if defined HAVE_EEZE || defined(__OpenBSD__) || defined(__NetBSD__)
    E_CONFIG_VAL(D, T, fuzzy, INT);
 #endif
 
@@ -1362,7 +1362,7 @@ e_modapi_init(E_Module *m)
         battery_config->alert_timeout = 0;
         battery_config->suspend_below = 0;
         battery_config->desktop_notifications = 0;
-#if defined HAVE_EEZE || defined(__OpenBSD__)
+#if defined HAVE_EEZE || defined(__OpenBSD__) || defined(__NetBSD__)
         battery_config->fuzzy = 0;
 #endif
      }
