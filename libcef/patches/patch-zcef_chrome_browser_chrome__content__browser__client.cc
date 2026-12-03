$NetBSD$

--- chrome/browser/chrome_content_browser_client.orig	2026-11-22 09:11:40.912874063 +0300
+++ chrome/browser/chrome_content_browser_client.cc	2026-11-22 09:11:40.912874063 +0300
@@ -6937,7 +6937,7 @@
   }
 }
 
-void ChromeContentBrowserClient::ConfigureNetworkContextParams(
+bool ChromeContentBrowserClient::ConfigureNetworkContextParams(
     content::BrowserContext* context,
     bool in_memory,
     const base::FilePath& relative_partition_path,
@@ -6955,6 +6955,7 @@
     network_context_params->user_agent = GetUserAgent();
     network_context_params->accept_language = GetApplicationLocale();
   }
+  return true;
 }
 
 std::vector<base::FilePath>
