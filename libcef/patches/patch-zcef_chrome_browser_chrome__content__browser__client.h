$NetBSD$

--- chrome/browser/chrome_content_browser_client.orig	2026-11-22 06:31:51.921222880 +0300
+++ chrome/browser/chrome_content_browser_client.h	2026-11-22 06:31:51.928009746 +0300
@@ -766,7 +766,7 @@
       override;
   void OnNetworkServiceCreated(
       network::mojom::NetworkService* network_service) override;
-  void ConfigureNetworkContextParams(
+  bool ConfigureNetworkContextParams(
       content::BrowserContext* context,
       bool in_memory,
       const base::FilePath& relative_partition_path,
