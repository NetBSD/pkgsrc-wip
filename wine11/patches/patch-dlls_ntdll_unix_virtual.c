$NetBSD$

Workaround mprotect behavior on NetBSD

mmap call on NetBSD must define the permissions we will
request with mprotect later. Use PROT_MPROTECT macro to
define those future permissions.

--- dlls/ntdll/unix/virtual.c.orig	2026-11-25 09:51:36.287117015 +0000
+++ dlls/ntdll/unix/virtual.c
@@ -274,6 +274,9 @@ void *anon_mmap_fixed( void *start, size
 {
     assert( !((UINT_PTR)start & host_page_mask) );
     assert( !(size & host_page_mask) );
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)
+    prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
 
     return mmap( start, size, prot, MAP_PRIVATE | MAP_ANON | MAP_FIXED | flags, -1, 0 );
 }
@@ -283,6 +286,10 @@ void *anon_mmap_alloc( size_t size, int 
 {
     assert( !(size & host_page_mask) );
 
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)
+    prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
+
     return mmap( NULL, size, prot, MAP_PRIVATE | MAP_ANON, -1, 0 );
 }
 
@@ -563,8 +570,10 @@ static void mem_area_remove_view( struct
 static void *anon_mmap_tryfixed( void *start, size_t size, int prot, int flags )
 {
     void *ptr;
-
-#if defined(__FreeBSD__) || defined(__FreeBSD_kernel__)
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)    
+    prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
+#if defined(__FreeBSD__) || defined(__FreeBSD_kernel__)    
     ptr = mmap( start, size, prot, MAP_FIXED | MAP_EXCL | MAP_PRIVATE | MAP_ANON | flags, -1, 0 );
     if (ptr == MAP_FAILED && errno == EINVAL) errno = EEXIST;
 #elif defined(__APPLE__)
@@ -1967,7 +1976,7 @@ static NTSTATUS map_file_into_view( stru
 {
     char *map_addr, *host_addr;
     size_t map_size, host_size;
-    int prot = PROT_READ | PROT_WRITE;
+    int prot = PROT_READ | PROT_WRITE | PROT_EXEC;
     unsigned int flags = MAP_FIXED;
 
     assert( start < view->size );
@@ -1998,8 +2007,11 @@ static NTSTATUS map_file_into_view( stru
        and if alignment is correct */
     if ((!removable || (flags & MAP_SHARED)) && host_addr == map_addr && host_size == map_size)
     {
-        if (mmap( host_addr, host_size, prot, flags, fd, offset ) != MAP_FAILED)
-            return STATUS_SUCCESS;
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)
+      prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
+      if (mmap( host_addr, host_size, prot, flags, fd, offset ) != MAP_FAILED)
+	return STATUS_SUCCESS;
 
         switch (errno)
         {
@@ -2340,8 +2352,12 @@ static NTSTATUS map_pe_header( void *ptr
     map_size &= ~host_page_mask;
 
     if (!*removable && map_size)
-    {
-        if (mmap( ptr, map_size, PROT_READ | PROT_WRITE, MAP_FIXED | MAP_PRIVATE, fd, 0 ) != MAP_FAILED)
+    {      
+        int prot = PROT_READ | PROT_WRITE;
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)
+        prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
+        if (mmap( ptr, map_size, prot, MAP_FIXED | MAP_PRIVATE, fd, 0 ) != MAP_FAILED)
         {
             if (size > map_size) pread( fd, (char *)ptr + map_size, size - map_size, map_size );
             return STATUS_SUCCESS;
@@ -2376,10 +2392,14 @@ static void *get_host_addr_space_limit(v
     return (void *)0x7ffffe000000;
 #elif defined _WIN64
     UINT_PTR addr = (UINT_PTR)1 << 63;
+    int prot = PROT_NONE;
 
     while (addr >> 32)
     {
-        void *ret = mmap( (void *)addr, host_page_size, PROT_NONE,
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)
+        prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
+        void *ret = mmap( (void *)addr, host_page_size, prot,
                           MAP_FIXED_NOREPLACE | MAP_PRIVATE | MAP_ANON, -1, 0 );
         if (ret != MAP_FAILED)
         {
@@ -4130,14 +4150,18 @@ void virtual_map_user_shared_data(void)
     unsigned int status;
     HANDLE section;
     int res, fd, needs_close;
+    int prot = PROT_READ;
 
     if ((status = NtOpenSection( &section, SECTION_ALL_ACCESS, &attr )))
     {
         ERR( "failed to open the USD section: %08x\n", status );
         exit(1);
     }
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)
+    prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
     if ((res = server_get_unix_fd( section, 0, &fd, &needs_close, NULL, NULL )) ||
-        (user_shared_data != mmap( user_shared_data, page_size, PROT_READ, MAP_SHARED|MAP_FIXED, fd, 0 )))
+        (user_shared_data != mmap( user_shared_data, page_size, prot, MAP_SHARED|MAP_FIXED, fd, 0 )))
     {
         ERR( "failed to remap the process USD: %d\n", res );
         exit(1);
@@ -4161,14 +4185,18 @@ void virtual_init_user_shared_data(void)
     unsigned int status;
     HANDLE section;
     int res, fd, needs_close;
+    int prot = PROT_READ | PROT_WRITE;
 
     if ((status = NtOpenSection( &section, SECTION_ALL_ACCESS, &attr )))
     {
         ERR( "failed to open the USD section: %08x\n", status );
         exit(1);
     }
+#if defined(__NetBSD__) && defined(PROT_MPROTECT)
+    prot |= PROT_MPROTECT(PROT_READ | PROT_WRITE | PROT_EXEC);
+#endif
     if ((res = server_get_unix_fd( section, 0, &fd, &needs_close, NULL, NULL )) ||
-        (data = mmap( NULL, sizeof(*data), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0 )) == MAP_FAILED)
+        (data = mmap( NULL, sizeof(*data), prot, MAP_SHARED, fd, 0 )) == MAP_FAILED)
     {
         ERR( "failed to remap the process USD: %d\n", res );
         exit(1);
