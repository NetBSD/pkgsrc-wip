$NetBSD$

Statfs is not available in NetBSD anymore. Use statvfs.

--- dlls/ntdll/unix/file.c.orig	2026-11-06 09:49:34.075987544 +0000
+++ dlls/ntdll/unix/file.c
@@ -7182,7 +7182,7 @@ NTSTATUS WINAPI NtQueryVolumeInformation
         if (!get_mountmgr_fs_info( handle, fd, &drive, sizeof(drive) )) fs_type = drive.fs_type;
         else
         {
-            struct statfs stfs;
+            struct statvfs stfs;
 
             if (!fstatfs( fd, &stfs ))
             {
