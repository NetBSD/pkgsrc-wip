$NetBSD$

* Part of patchset to build electron on NetBSD
* Based on OpenBSD's chromium patches, 
  FreeBSD's electron patches, and pkgsrc's nodejs patches

--- chrome/browser/file_system_access/chrome_file_system_access_permission_context.cc.orig	2026-12-06 14:23:25.781126164 +0000
+++ chrome/browser/file_system_access/chrome_file_system_access_permission_context.cc
@@ -319,213 +319,136 @@ bool MaybeIsLocalUNCPath(const base::Fil
 }
 #endif
 
-// A wrapper around `base::NormalizeFilePath` that returns its result instead of
-// using an out parameter.
-base::FilePath NormalizeFilePath(const base::FilePath& path) {
-  base::FilePath absolute_path = path;
-  if (!absolute_path.IsAbsolute()) {
-    absolute_path = base::MakeAbsoluteFilePath(absolute_path);
-  }
-
-  if (absolute_path.empty()) {
-    return absolute_path;
-  }
-
-  // TODO(crbug.com/368130513O): On Windows, this call will fail if the target
-  // file path is greater than MAX_PATH. We should decide how to handle this
-  // scenario.
-  // If the path is invalid, the `base::NormalizeFilePath` will also return
-  // false, so we return the empty path.
-  base::FilePath normalized_path;
-  if (!base::NormalizeFilePath(absolute_path, &normalized_path)) {
-    return absolute_path;
-  }
-  CHECK_EQ(path.empty(), normalized_path.empty());
-  return normalized_path;
-}
-
-using BlockType = ChromeFileSystemAccessPermissionContext::BlockType;
-
-std::unique_ptr<ChromeFileSystemAccessPermissionContext::BlockPathRules>
-GenerateBlockPaths(bool should_normalize_file_path) {
-  using BlockPath = ChromeFileSystemAccessPermissionContext::BlockPath;
-  static constexpr BlockPath kBlockPaths[] = {
-      // Don't allow users to share their entire home directory, entire desktop
-      // or entire documents folder, but do allow sharing anything inside those
-      // directories not otherwise blocked.
-      BlockPath::CreateRelative(base::DIR_HOME, BlockType::kDontBlockChildren),
-      BlockPath::CreateRelative(base::DIR_USER_DESKTOP,
-                                BlockType::kDontBlockChildren),
-      BlockPath::CreateRelative(chrome::DIR_USER_DOCUMENTS,
-                                BlockType::kDontBlockChildren),
-      // Similar restrictions for the downloads directory.
-      BlockPath::CreateRelative(chrome::DIR_DEFAULT_DOWNLOADS,
-                                BlockType::kDontBlockChildren),
-      BlockPath::CreateRelative(chrome::DIR_DEFAULT_DOWNLOADS_SAFE,
-                                BlockType::kDontBlockChildren),
-      // The Chrome installation itself should not be modified by the web.
-      BlockPath::CreateRelative(base::DIR_EXE, BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_MODULE, BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_ASSETS, BlockType::kBlockAllChildren),
-      // And neither should the configuration of at least the currently running
-      // Chrome instance (note that this does not take --user-data-dir command
-      // line overrides into account).
-      BlockPath::CreateRelative(chrome::DIR_USER_DATA,
-                                BlockType::kBlockAllChildren),
-      // ~/.ssh is pretty sensitive on all platforms, so block access to that.
-      BlockPath::CreateRelative(base::DIR_HOME, FILE_PATH_LITERAL(".ssh"),
-                                BlockType::kBlockAllChildren),
-      // And limit access to ~/.gnupg as well.
-      BlockPath::CreateRelative(base::DIR_HOME, FILE_PATH_LITERAL(".gnupg"),
-                                BlockType::kBlockAllChildren),
-#if BUILDFLAG(IS_WIN)
-      // Some Windows specific directories to block, basically all apps, the
-      // operating system itself, as well as configuration data for apps.
-      BlockPath::CreateRelative(base::DIR_PROGRAM_FILES,
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_PROGRAM_FILESX86,
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_PROGRAM_FILES6432,
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_WINDOWS,
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_ROAMING_APP_DATA,
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_LOCAL_APP_DATA,
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_COMMON_APP_DATA,
-                                BlockType::kBlockAllChildren),
-      // Opening a file from an MTP device, such as a smartphone or a camera, is
-      // implemented by Windows as opening a file in the temporary internet
-      // files directory. To support that, allow opening files in that
-      // directory, but not whole directories.
-      BlockPath::CreateRelative(base::DIR_IE_INTERNET_CACHE,
-                                BlockType::kBlockNestedDirectories),
-      // Block */.git/hooks on Windows, see crbug.com/465668234.
-      BlockPath::CreateSuffix(FILE_PATH_LITERAL(".git/hooks"),
-                              BlockType::kBlockWrite),
-#endif
-#if BUILDFLAG(IS_MAC)
-      // Similar Mac specific blocks.
-      BlockPath::CreateRelative(base::DIR_APP_DATA,
-                                BlockType::kBlockAllChildren),
-      // Block access to the current bundle directory.
-      BlockPath::CreateRelative(chrome::DIR_OUTER_BUNDLE,
-                                BlockType::kBlockAllChildren),
-      // Block access to the user's Applications directory.
-      BlockPath::CreateRelative(base::DIR_HOME,
-                                FILE_PATH_LITERAL("Applications"),
-                                BlockType::kBlockAllChildren),
-      // Block access to the root Applications directory.
-      BlockPath::CreateAbsolute(FILE_PATH_LITERAL("/Applications"),
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_HOME, FILE_PATH_LITERAL("Library"),
-                                BlockType::kBlockAllChildren),
-      // Allow access to other cloud files, such as Google Drive.
-      BlockPath::CreateRelative(base::DIR_HOME,
-                                FILE_PATH_LITERAL("Library/CloudStorage"),
-                                BlockType::kDontBlockChildren),
-      // Allow the site to interact with data from its corresponding natively
-      // installed (sandboxed) application. It would be nice to limit a site to
-      // access only _its_ corresponding natively installed application, but
-      // unfortunately there's no straightforward way to do that. See
-      // https://crbug.com/40095723#comment23.
-      BlockPath::CreateRelative(base::DIR_HOME,
-                                FILE_PATH_LITERAL("Library/Containers"),
-                                BlockType::kDontBlockChildren),
-      // Allow access to iCloud files...
-      BlockPath::CreateRelative(base::DIR_HOME,
-                                FILE_PATH_LITERAL("Library/Mobile Documents"),
-                                BlockType::kDontBlockChildren),
-      // ... which may also appear at this directory.
-      BlockPath::CreateRelative(
-          base::DIR_HOME,
-          FILE_PATH_LITERAL("Library/Mobile Documents/com~apple~CloudDocs"),
-          BlockType::kDontBlockChildren),
-#endif
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
-      // On Linux also block access to devices via /dev.
-      BlockPath::CreateAbsolute(FILE_PATH_LITERAL("/dev"),
-                                BlockType::kBlockAllChildren),
-      // And security sensitive data in /proc and /sys.
-      BlockPath::CreateAbsolute(FILE_PATH_LITERAL("/proc"),
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateAbsolute(FILE_PATH_LITERAL("/sys"),
-                                BlockType::kBlockAllChildren),
-      // And system files in /boot and /etc.
-      BlockPath::CreateAbsolute(FILE_PATH_LITERAL("/boot"),
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateAbsolute(FILE_PATH_LITERAL("/etc"),
-                                BlockType::kBlockAllChildren),
-      // And block all of ~/.config, matching the similar restrictions on mac
-      // and windows.
-      BlockPath::CreateRelative(base::DIR_HOME, FILE_PATH_LITERAL(".config"),
-                                BlockType::kBlockAllChildren),
-      // Block ~/.dbus as well, just in case, although there probably isn't much
-      // a website can do with access to that directory and its contents.
-      BlockPath::CreateRelative(base::DIR_HOME, FILE_PATH_LITERAL(".dbus"),
-                                BlockType::kBlockAllChildren),
-#endif
-#if BUILDFLAG(IS_ANDROID)
-      BlockPath::CreateRelative(base::DIR_ANDROID_APP_DATA,
-                                BlockType::kBlockAllChildren),
-      BlockPath::CreateRelative(base::DIR_CACHE, BlockType::kBlockAllChildren),
-#endif
-      // TODO(crbug.com/40095723): Refine this list, for example add
-      // XDG_CONFIG_HOME when it is not set ~/.config?
-  };
+// This patch moves the deleted content from this file over to
+// chrome/browser/file_system_access/chrome_file_system_access_permission_context.h.
+// NOTE IF THERE IS A CONFLICT ABOVE, you will need to copy the changes in the
+// removed block over to chrome_file_system_access_permission_context.h.
+
+// Returns true if `child_components` is the same as or a descendant of
+// `parent_components`, ignoring case differences.
+bool IsPathOrDescendantIgnoreCase(
+    const std::vector<base::FilePath::StringType>& parent_components,
+    const std::vector<base::FilePath::StringType>& child_components) {
+  if (parent_components.empty() ||
+      parent_components.size() > child_components.size()) {
+    return false;
+  }
 
-  // ChromeOS supports multi-user sign-in. base::DIR_HOME only returns the
-  // profile path for the primary user, the first user to sign in. We want to
-  // use the `profile_path` instead since that's associated with user that
-  // initiated this blocklist check.
-  //
-  // TODO(crbug.com/375490221): Improve the ChromeOS blocklist logic.
-  constexpr bool kUseProfilePathForDirHome = BUILDFLAG(IS_CHROMEOS);
-  // Populate the hard-coded rules.
-  auto block_path_rules = std::make_unique<
-      ChromeFileSystemAccessPermissionContext::BlockPathRules>();
-
-  for (const auto& blocked_path : kBlockPaths) {
-    base::FilePath path;
-    switch (blocked_path.block_path_type) {
-      case ChromeFileSystemAccessPermissionContext::BlockPathType::kAbsolute: {
-        CHECK(blocked_path.path);
-        path = base::FilePath(blocked_path.path);
-        break;
-      }
-      case ChromeFileSystemAccessPermissionContext::BlockPathType::kRelative: {
-        CHECK(blocked_path.base_path_key);
-        if (kUseProfilePathForDirHome &&
-            blocked_path.base_path_key == base::DIR_HOME) {
-          block_path_rules->profile_based_block_path_rules_.emplace_back(
-              blocked_path.path, blocked_path.block_type);
-          continue;
-        }
+  return std::equal(parent_components.begin(), parent_components.end(),
+                    child_components.begin(),
+                    base::FilePath::CompareEqualIgnoreCase);
+}
+
+// Returns true if `parent_components` is a strict parent of
+// `child_components`, ignoring case differences.
+bool IsParentIgnoreCase(
+    const std::vector<base::FilePath::StringType>& parent_components,
+    const std::vector<base::FilePath::StringType>& child_components) {
+  return parent_components.size() < child_components.size() &&
+         IsPathOrDescendantIgnoreCase(parent_components, child_components);
+}
+
+// Checks if write access (`kSave` or `kProgrammaticWrite`) to `path` should be
+// blocked by a `*/.git` rule rooted at `git_dir`.
+//
+// Creating or overwriting the `.git` entry itself (directory or gitfile
+// pointer) is always blocked, as are configuration, hook, submodule, worktree,
+// `commondir`, and `objects/info` paths that control what Git executes. A
+// narrow allowlist of repository data, ref, and index paths under an existing
+// `.git` directory remains writable so web-based Git clients (e.g.
+// isomorphic-git) continue to work.
+bool ShouldBlockAccessToGitPath(const base::FilePath& git_dir,
+                                const base::FilePath& path,
+                                HandleType handle_type) {
+  base::FilePath relative_path;
+  if (!git_dir.AppendRelativePath(path, &relative_path) ||
+      relative_path.ReferencesParent()) {
+    return true;
+  }
 
-        if (!base::PathService::Get(blocked_path.base_path_key.value(),
-                                    &path)) {
-          continue;
-        }
+  const std::vector<base::FilePath::StringType> rel_components =
+      relative_path.GetComponents();
+  // `FilePath(".").GetComponents()` is empty when `path` is `<repo>/.git/.`.
+  if (rel_components.empty()) {
+    return true;
+  }
 
-        if (blocked_path.path) {
-          path = path.Append(blocked_path.path);
-        }
-        break;
-      }
-      case ChromeFileSystemAccessPermissionContext::BlockPathType::kSuffix: {
-        block_path_rules->suffix_block_path_rules_.emplace_back(
-            blocked_path.path, blocked_path.block_type);
-        continue;
+  for (const auto& component : rel_components) {
+    if (component == base::FilePath::kCurrentDirectory ||
+        base::FilePath::CompareEqualIgnoreCase(component,
+                                               FILE_PATH_LITERAL(".git"))) {
+      return true;
+    }
+  }
+
+  // Subtrees under `.git` whose contents hold repository data, refs, or
+  // reflogs rather than executable hooks or configuration.
+  static constexpr base::FilePath::StringViewType kAllowedGitDirectories[] = {
+      FILE_PATH_LITERAL("objects"),
+      FILE_PATH_LITERAL("refs"),
+      FILE_PATH_LITERAL("reftable"),
+      FILE_PATH_LITERAL("logs"),
+  };
+  for (const auto& allowed_dir : kAllowedGitDirectories) {
+    if (base::FilePath::CompareEqualIgnoreCase(rel_components[0],
+                                               allowed_dir)) {
+      if (rel_components.size() == 1) {
+        return handle_type != HandleType::kDirectory;
+      }
+      // Block `.git/objects/info` (such as `alternates` and `http-alternates`),
+      // which can redirect object lookups outside the repository.
+      if (allowed_dir == FILE_PATH_LITERAL("objects") &&
+          base::FilePath::CompareEqualIgnoreCase(rel_components[1],
+                                                 FILE_PATH_LITERAL("info"))) {
+        return true;
       }
+      return false;
     }
+  }
 
-    block_path_rules->block_path_rules_.emplace_back(
-        should_normalize_file_path ? NormalizeFilePath(path) : path,
-        blocked_path.block_type);
+  // Top-level files (and atomic lock/staging files) directly under `.git` that
+  // web-based Git clients (e.g. isomorphic-git) update during normal staging,
+  // commit, checkout, branch, fetch, and merge workflows. These files are safe
+  // to allow because Git parses them strictly as binary index entries, hex
+  // object IDs, `ref:` targets, or plain-text commit messages; unlike `config`,
+  // `hooks/*`, `commondir`, `gitdir`, or `objects/info/alternates`, they cannot
+  // configure external commands or redirect Git's repository/object lookup.
+  if (rel_components.size() == 1 && handle_type == HandleType::kFile) {
+    static constexpr base::FilePath::StringViewType kAllowedGitFiles[] = {
+        // Staging area updated by `add`, `checkout`, and `reset`.
+        FILE_PATH_LITERAL("index"),
+        FILE_PATH_LITERAL("index.lock"),
+        // Compacted ref table (`<oid> <refname>`) updated by `fetch` / `gc`.
+        FILE_PATH_LITERAL("packed-refs"),
+        FILE_PATH_LITERAL("packed-refs.lock"),
+        FILE_PATH_LITERAL("packed-refs.new"),
+        // Shallow-clone commit boundary OIDs updated by shallow `fetch`.
+        FILE_PATH_LITERAL("shallow"),
+        FILE_PATH_LITERAL("shallow.lock"),
+        // Current branch symref / commit OID and pseudorefs updated by
+        // `commit`, `checkout`, `fetch`, `merge`, `cherry-pick`, and `revert`.
+        FILE_PATH_LITERAL("HEAD"),
+        FILE_PATH_LITERAL("HEAD.lock"),
+        FILE_PATH_LITERAL("ORIG_HEAD"),
+        FILE_PATH_LITERAL("ORIG_HEAD.lock"),
+        FILE_PATH_LITERAL("FETCH_HEAD"),
+        FILE_PATH_LITERAL("MERGE_HEAD"),
+        FILE_PATH_LITERAL("CHERRY_PICK_HEAD"),
+        FILE_PATH_LITERAL("REVERT_HEAD"),
+        // Plain-text commit/merge message and mode state (`no-ff`).
+        FILE_PATH_LITERAL("MERGE_MSG"),
+        FILE_PATH_LITERAL("MERGE_MODE"),
+        FILE_PATH_LITERAL("COMMIT_EDITMSG"),
+    };
+    for (const auto& allowed_file : kAllowedGitFiles) {
+      if (base::FilePath::CompareEqualIgnoreCase(rel_components[0],
+                                                 allowed_file)) {
+        return false;
+      }
+    }
   }
 
-  return block_path_rules;
+  return true;
 }
 
 // Checks if `path` should be blocked by the `rules`.
