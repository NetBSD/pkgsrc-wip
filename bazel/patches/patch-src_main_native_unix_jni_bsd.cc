$NetBSD: patch-src_main_native_unix_jni_bsd.cc,v 1.1 2026/11/07 00:00:00 wiz Exp $

# Enable HAVE_EXTATTR and HAVE_SYSCTLBYNAME for __NetBSD__ too (NetBSD provides
# sysctlbyname(3) and extattr), so the BSD JNI implementation compiles on NetBSD.

--- src/main/native/unix_jni_bsd.cc.orig
+++ src/main/native/unix_jni_bsd.cc
@@ -12,7 +12,7 @@
 // See the License for the specific language governing permissions and
 // limitations under the License.
 
-#if defined(__FreeBSD__)
+#if defined(__FreeBSD__) || defined(__NetBSD__)
 # define HAVE_EXTATTR
 # define HAVE_SYSCTLBYNAME
 #elif defined(__OpenBSD__)
