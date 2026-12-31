$NetBSD$

Add the NetBSD family to the native-library selection rules (the OsFamilyDetector pattern has no NetBSD token).

--- build/dev-dist-tools/crates/jarpack/src/nativelib.rs
+++ build/dev-dist-tools/crates/jarpack/src/nativelib.rs
@@ -13,6 +13,7 @@
     Windows,
     MacOS,
     Linux,
+    NetBSD,
 }
 
 impl Family {
@@ -21,6 +22,7 @@
             Self::Windows => "windows",
             Self::MacOS => "darwin",
             Self::Linux => "linux",
+            Self::NetBSD => "netbsd",
         }
     }
 
@@ -29,6 +31,7 @@
             "windows" => Some(Self::Windows),
             "darwin" => Some(Self::MacOS),
             "linux" => Some(Self::Linux),
+            "netbsd" => Some(Self::NetBSD),
             _ => None,
         }
     }
@@ -103,6 +106,8 @@
 /// It gives the answer of a leftmost-first match. A token can start at 0 or after a `-` or a `/`. The leftmost start
 /// that one alternative matches wins, and at that start the first alternative in the pattern order wins.
 ///
+/// The NetBSD port adds one alternative the pattern lacks, a `netbsd[-/]` token after `linux`; see [`family_token_at`].
+///
 /// The Kotlin `IGNORE_CASE` also folds U+017F LATIN SMALL LETTER LONG S to `s`. This function folds ASCII case only, so
 /// [`select`] refuses an entry that is not ASCII. A non-ASCII byte matches no token, and every start is a character
 /// boundary.
@@ -127,6 +132,9 @@
         Some(FamilyToken::NoFamily)
     } else if word_and_separator("linux") {
         Some(FamilyToken::Family(Family::Linux))
+    } else if word_and_separator("netbsd") {
+        // NetBSD port addition: the `OsFamilyDetector` pattern has no NetBSD token.
+        Some(FamilyToken::Family(Family::NetBSD))
     } else {
         None
     }
