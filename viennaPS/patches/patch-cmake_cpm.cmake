$NetBSD$

avoid download, instead DEPENDS+=

--- cmake/cpm.cmake.orig	2026-12-24 04:47:01.000000000 +0900
+++ cmake/cpm.cmake	2027-01-02 18:02:16.839644025 +0900
@@ -16,8 +16,6 @@ get_filename_component(CPM_DOWNLOAD_LOCATION ${CPM_DOW
 # Expand relative path. This is important if the provided path contains a tilde (~)
 get_filename_component(CPM_DOWNLOAD_LOCATION ${CPM_DOWNLOAD_LOCATION} ABSOLUTE)
 
-file(DOWNLOAD
-     https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake
-     ${CPM_DOWNLOAD_LOCATION} EXPECTED_HASH SHA256=${CPM_HASH_SUM})
 
+set(CPM_DOWNLOAD_LOCATION @PREFIX@/share/cmake/Modules/CPM.cmake)
 include(${CPM_DOWNLOAD_LOCATION})
