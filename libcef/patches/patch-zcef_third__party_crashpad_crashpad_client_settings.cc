$NetBSD$

CEF reconciling patch: implements GetNextUploadAttemptTime/SetBackoffStep and
bumps kSettingsVersion to 2 (replaces the skipped CEF crashpad_tp_1995.patch
settings.cc changes).

--- third_party/crashpad/crashpad/client/settings.orig
+++ third_party/crashpad/crashpad/client/settings.cc
@@ -122,7 +122,7 @@
   // Version number only used for incompatible changes to Data. Do not change
   // this when adding additional fields at the end. Modifying `kSettingsVersion`
   // will wipe away the entire struct when reading from other versions.
-  static constexpr uint32_t kSettingsVersion = 1;
+  static constexpr uint32_t kSettingsVersion = 2;
 
   enum Options : uint32_t {
     kUploadsEnabled = 1 << 0,
@@ -133,6 +133,9 @@
            options(0),
            padding_0(0),
            last_upload_attempt_time(0),
+           next_upload_attempt_time(0),
+           backoff_step(0),
+           padding_1(0),
            client_id() {}
 
   uint32_t magic;
@@ -140,6 +143,9 @@
   uint32_t options;
   uint32_t padding_0;
   int64_t last_upload_attempt_time;  // time_t
+  int64_t next_upload_attempt_time;  // time_t
+  uint32_t backoff_step;
+  uint32_t padding_1;
   UUID client_id;
 };
 
@@ -296,6 +302,56 @@
   return now >= lock_timestamp + lockfile_ttl;
 }
 #endif  // !CRASHPAD_FLOCK_ALWAYS_SUPPORTED
+
+bool Settings::GetNextUploadAttemptTime(time_t* time) {
+  DCHECK(initialized().is_valid());
+
+  Data settings;
+  if (!OpenAndReadSettings(&settings))
+    return false;
+
+  *time = InRangeCast<time_t>(settings.next_upload_attempt_time,
+                              std::numeric_limits<time_t>::max());
+  return true;
+}
+
+bool Settings::SetNextUploadAttemptTime(time_t time) {
+  DCHECK(initialized().is_valid());
+
+  Data settings;
+  ScopedLockedFileHandle handle = OpenForWritingAndReadSettings(&settings);
+  if (!handle.is_valid())
+    return false;
+
+  settings.next_upload_attempt_time = InRangeCast<int64_t>(time, 0);
+
+  return WriteSettings(handle.get(), settings);
+}
+
+bool Settings::GetBackoffStep(int* step) {
+  DCHECK(initialized().is_valid());
+
+  Data settings;
+  if (!OpenAndReadSettings(&settings))
+    return false;
+
+  *step =
+      InRangeCast<int>(settings.backoff_step, std::numeric_limits<int>::max());
+  return true;
+}
+
+bool Settings::SetBackoffStep(int step) {
+  DCHECK(initialized().is_valid());
+
+  Data settings;
+  ScopedLockedFileHandle handle = OpenForWritingAndReadSettings(&settings);
+  if (!handle.is_valid())
+    return false;
+
+  settings.backoff_step = InRangeCast<uint32_t>(step, 0);
+
+  return WriteSettings(handle.get(), settings);
+}
 
 // static
 Settings::ScopedLockedFileHandle Settings::MakeScopedLockedFileHandle(
