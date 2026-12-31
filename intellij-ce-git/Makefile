# $NetBSD$

DISTNAME=	intellij-community
PKGNAME=	intellij-ce-git-${VERSION}
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=JetBrains/}
GITHUB_PROJECT=	intellij-community
GITHUB_TAG=	${SHA}
EXTRACT_SUFX=	.zip
FETCH_USING=	curl

# The Android modules are a separate repo (getPlugins.sh clones them from the
# private git://git.jetbrains.org into the tree root as `android`). A public mirror
# exists at JetBrains/android; fetch it as a second distfile - it unpacks next to
# WRKSRC, and post-extract moves it into place (see below).
#
# Assign (not +=) so the primary GitHub distfile is kept: bsd.fetch-vars.mk does
# `DISTFILES?= ${DEFAULT_DISTFILES}`, and a bare `DISTFILES+=` here would define
# DISTFILES first and suppress the `${DISTNAME}-${GITHUB_TAG}.zip` main entry.
#
# v0.0.26.tar.gz is the hermeticbuild/toml2json source, a build tool of the Bazel module
# graph: the rules_rs `crate` extension parses every `.cargo/config.toml` with it. Upstream
# ships no NetBSD binary (only darwin/linux/windows), so this package builds it with the
# system Rust; files/rules_rs-0.2.1-netbsd.patch wraps the binary in the
# `@toml2json_netbsd_amd64` repository the extension looks up on this host.
#
# jna-5.19.1.tar.gz is the JNA source snapshot: the maven jar the build fetches for the bundled
# JNA library (@lib//:libraries-jna-jna) carries no NetBSD jnidispatch - JNA publishes darwin/linux/
# windows only - so do-build compiles one from this source (see the JNA step there) and the
# genrule of patch-libraries_jna_BUILD.bazel merges it into the jar as
# com/sun/jna/netbsd-x86-64/libjnidispatch.so. JNA_VERSION must stay in sync with that maven jar:
# the JNA_JNI_VERSION stamped into the native has to equal the VERSION_NATIVE constant baked into
# the jar's Version class (7.0.4 for 5.19.1 - ant rewrites the native Makefile default 5.1.0 at
# jar build time), or JNA rejects the library at load time.
#
# Fetch URL mechanics: the per-file site variable is SITES.<distfile> (fetch.mk only `?=`s it
# from the global MASTER_SITES otherwise); the fetch URL is `site + distfile name`, except a
# site starting with `-`, which is the full URL - the same form github.mk uses for submodules.
# The toml2json distfile name fits the github.com /archive/ short form, and curl follows the
# redirect to codeload. The android distfile name (android-<sha>.zip) fits no short form - the
# codeload ref is the bare SHA - so it uses the `-` full-URL form.
# The version pins must be defined BEFORE the DISTFILES/SITES lines that
# interpolate them into NAMES: bmake expands an assignment's name at parse
# time, so `SITES.android-${ANDROID_SHA}.zip` written with ANDROID_SHA below
# registers under the empty name `SITES.android-.zip` - the per-file site is
# then silently ignored and fetch falls back to MASTER_SITES (404). The values
# stay lazy, so interpolations inside the URLs themselves are unaffected.
ANDROID_SHA=	9acf2bf8c8216a966a7c3ab9424d07d145372c95
JNA_VERSION=	5.19.1
MPP_VERSION=	1.1.5

DISTFILES=	${DEFAULT_DISTFILES} android-${ANDROID_SHA}.zip v0.0.26.tar.gz jna-${JNA_VERSION}.tar.gz markdown-preview-plus-${MPP_VERSION}.zip
SITES.android-${ANDROID_SHA}.zip=	-https://codeload.github.com/JetBrains/android/zip/${ANDROID_SHA}
SITES.v0.0.26.tar.gz=	https://github.com/hermeticbuild/toml2json/archive/
SITES.jna-${JNA_VERSION}.tar.gz=	-https://github.com/java-native-access/jna/archive/${JNA_VERSION}.tar.gz
# The JetBrains Marketplace artifact of the "Mermaid & Markdown Preview" plugin
# (dev.sellerkit.markdownpreviewplus): a self-contained JCEF-based preview (bundles its own
# flexmark parser and mermaid) installed into the IDE home by do-install. It renders markdown
# tables and mermaid diagrams correctly, working around the built-in preview whose
# baseStyles/default.css forces display:block on <table> (tables render broken under remote
# JCEF on this platform). The zip carries the standard plugin layout (markdown-preview-plus/
# lib/*.jar) and extracts next to WRKSRC; its idea-version is since-build=262 with no
# until-build. The /files/<pluginId>/<updateId>/ path is version-specific - bump MPP_VERSION
# and this URL together (the pluginId/updateId pair comes from the marketplace redirect).
SITES.markdown-preview-plus-${MPP_VERSION}.zip=	https://plugins.jetbrains.com/files/34045/1236317/

MAINTAINER=	you@NetBSD.org
HOMEPAGE=	https://github.com/JetBrains/intellij-community
COMMENT=	JetBrains IntelliJ IDEA Community Edition (built from source)
LICENSE=	apache-2.0

# Pin a specific master commit for reproducibility. Bump by changing SHA and
# re-running `make fetch && make distinfo`.
SHA=	f5b004fa5b0638f52c5ec5535f594148d43506e3
VERSION=	271

# Bazel 9.x (open-source) is required; the tree's wip/bazel provides it.
BZL=		${PREFIX}/bin/bazel
BAZEL_OUT_ROOT=	${WRKDIR}/bazel-out

DEPENDS+=	intellij-fsnotifier-[0-9]*:../../sysutils/intellij-fsnotifier

# The JBR the build compiles against and the installed IDE runs on: wip/jbr25 installs ${PREFIX}/java/jbr25, and
# patch-build_jbr-toolchains.bzl points the netbsd java toolchain at it (JBR_NETBSD_HOME below). Nothing is
# downloaded or copied - java_runtime(java_home=...) denotes the non-hermetic runtime at that path.
DEPENDS+=	jbr25-[0-9]*:../../wip/jbr25

# The system Rust builds the toml2json helper (see the DISTFILES comment above) before Bazel runs.
BUILD_DEPENDS+=	rust-[0-9]*:../../lang/rust

# The hermetic coreutils toolchain of bazel_lib (copy_file and friends) has no published NetBSD binary;
# the coreutils part of bazel_lib-3.2.2-netbsd.patch wraps the g-prefixed GNU tools of this package
# (${PREFIX}/bin/gcp, ...) as its toolchain binary - see COREUTILS_NETBSD_PREFIX in do-build below.
BUILD_DEPENDS+=	coreutils-[0-9]*:../../sysutils/coreutils

# rules_python registers hermetic interpreters for darwin/linux/windows only; patch-MODULE.bazel registers its
# constraint-free runtime_env toolchain for this host, whose wrapper locates the interpreter as `python3` on PATH -
# a name the python314 package does not install. do-build stages that name in a ${WRKDIR}/pybin directory.
BUILD_DEPENDS+=	python314-[0-9]*:../../lang/python314

# protobuf publishes no prebuilt protoc release for NetBSD, so the proto_toolchain_guard of rules_jvm+ rejects the
# source-built fallback protoc. files/protobuf-36.2-netbsd-system-protoc.patch teaches the protobuf module the
# netbsd platform and wraps the system protoc (PROTOC_NETBSD in do-build) as the prebuilt toolchain binary. The
# module is pinned to 36.2 (patch-MODULE.bazel) so its Java runtime matches the gencode the system protoc emits.
BUILD_DEPENDS+=	protobuf-[0-9]*:../../devel/protobuf

# The JCEF plugin of the dev distribution takes its natives from the wip/jcef package: no jcef archive is published
# for NetBSD, so do-build packs ${PREFIX}/lib/jcef into a tarball the `jcef_netbsd_x64` repository rule of
# plugins/jcef/plugin/downloads.bzl wraps (see the JCEF_NETBSD_TARBALL below). The natives (libjcef.so,
# jcef_helper, cef_server) end up bundled in the IDE, but two files are still needed from the installed wip/jcef
# package at run time: the vmoptions pin ALT_CEF_SERVER_PATH to ${PREFIX}/lib/jcef/cef_server, and
# SharedMemory.java resolves the remote-JCEF frame-buffer JNI helper libshared_mem_helper.so next to it
# (the NetBSD branch of the wip/jcef SharedMemory.java patch) - neither is in the plugin bundle, hence a run
# dependency and not merely a build one.
DEPENDS+=	jcef-[0-9]*:../../wip/jcef

# The NetBSD jnidispatch of the bundled JNA library is compiled from the JNA source distfile (see the DISTFILES
# comment above) with gmake; DYNAMIC_LIBFFI links it against the system libffi, so the installed IDE needs that
# package at run time too (a DEPENDS package is present at build time as well).
BUILD_DEPENDS+=	gmake-[0-9]*:../../devel/gmake
DEPENDS+=	libffi-[0-9]*:../../devel/libffi

# The bundled JCEF natives link against the CEF shared library of wip/libcef (${PREFIX}/lib/cef/libcef.so), so the
# installed IDE needs that package at run time.
DEPENDS+=	libcef-[0-9]*:../../wip/libcef

# The Bazel server itself runs on openjdk21 (--server_javabase below).
USE_JAVA2=	21
USE_TOOLS+=	bash pax sed tar test unzip pkg-config

# JNA's dispatch.c compiles against jbr25's jawt_md.h, which includes the
# base-system <X11/Xlib.h> from ${X11BASE}/include; cwrapper rewrites that
# -I flag away unless the dir is passed through (and the .x11-buildlink farm
# it would rewrite to only exists with USE_X11).
USE_X11=	yes
BUILDLINK_PASSTHRU_DIRS+=	${X11BASE}/include

# The IDE home staged by do-install; the wrapper script in ${PREFIX}/bin starts it.
IDE_DIR=	lib/intellij-ce
PLIST_TYPE=	dynamic
INSTALLATION_DIRS+=	bin

# The Rust launcher hosts the JVM in-process (JNI), so the whole IDE runs under the
# launcher binary's PaX identity. Under global PaX MPROTECT (W^X) an unmarked process
# cannot commit the JVM's anonymous PROT_EXEC code cache: startup dies with
# "Could not reserve enough space in CodeHeap 'profiled nmethods'". The cargo-built
# launcher carries no exemption note of its own (jbr25's binaries do, but the note
# that matters for anonymous mmaps is the main executable's) - mark it post-install
# the same way wip/chromium marks lib/chromium/chrome. The bundled cef_server (the
# out-of-process CEF browser, V8 inside) carries the same JIT requirement.
NOT_PAX_MPROTECT_SAFE+=	lib/intellij-ce/bin/idea lib/intellij-ce/plugins/jcef/jcef/cef_server

# post-extract: move the android tree to the name the build expects (see the DISTFILES
# comment above). The rules_rs, bazel_lib, llvm, protobuf, platforms and rules_java patches fix external modules,
# which patches/ cannot reach: it patches WRKSRC only. The community MODULE.bazel references
# them as //:build/... labels, so copy them into the checkout.
post-extract:
	${MV} ${WRKDIR}/android-${ANDROID_SHA} ${WRKSRC}/android
	${CP} ${FILESDIR}/rules_rs-0.2.1-netbsd.patch ${WRKSRC}/build/
	${CP} ${FILESDIR}/bazel_lib-3.2.2-netbsd.patch ${WRKSRC}/build/
	${CP} ${FILESDIR}/llvm-0.8.25-netbsd-host-bsdtar.patch ${WRKSRC}/build/
	${CP} ${FILESDIR}/llvm-0.8.25-netbsd-tool-select-default.patch ${WRKSRC}/build/
	${CP} ${FILESDIR}/llvm-0.8.25-netbsd-system-ar.patch ${WRKSRC}/build/
	${CP} ${FILESDIR}/protobuf-36.2-netbsd-system-protoc.patch ${WRKSRC}/build/
	${CP} ${FILESDIR}/platforms-1.1.0-netbsd-host-os.patch ${WRKSRC}/build/
	${CP} ${FILESDIR}/rules_java-9.6.1-netbsd-singlejar.patch ${WRKSRC}/build/

# patch-build_jbr-toolchains.bzl spells the default JBR home as the @PREFIX@
# placeholder (patches must not hard-code the pkgsrc PREFIX); rewrite it to the
# real prefix after patching - pre-configure is the first stage whose files carry
# the patched content, the same pattern wip/jbr25 uses for its TimeZone_md.c.
SUBST_CLASSES+=		prefix
SUBST_STAGE.prefix=	pre-configure
SUBST_MESSAGE.prefix=	Substituting PREFIX in jbr-toolchains.bzl
SUBST_FILES.prefix=	build/jbr-toolchains.bzl
SUBST_VARS.prefix=	PREFIX

# Build dependencies are fetched through cache-redirector.jetbrains.com (maven jars, the
# launcher archive, platform downloads). That host stalls on transfers from this box unless
# the traffic is routed through a working proxy - route the domain via the proxy rules.

# --lockfile_mode=update: patches change module extension implementations, which invalidates the checked-in
# MODULE.bazel.lock (common.bazelrc sets --lockfile_mode=error otherwise). WRKSRC is disposable, so the updated
# lockfile may be written there.
#
# Before Bazel runs, four things the dev distribution needs but the checkout lacks on NetBSD are staged:
#   - the xplat launcher: `native/XPlatLauncher` builds with the system Rust (the same cargo that builds toml2json);
#     the launcher archive of the release process carries no NetBSD binary, so the plan takes `bin/netbsd/amd64/launcher`;
#   - fsnotifier: the static build of sysutils/intellij-fsnotifier goes to `bin/netbsd/amd64/fsnotifier`;
#   - the JCEF natives and jar: wip/jcef installs `${PREFIX}/lib/jcef/{libjcef.so,jcef_helper,cef_server,
#     libshared_mem_helper.so,jcef.jar}`; the three natives are packed into a tarball whose entries carry the `jcef/`
#     prefix the plugin layout transform expects, and named through JCEF_NETBSD_TARBALL for the `jcef_netbsd_x64`
#     repository rule (plugins/jcef/plugin/downloads.bzl); the jar - built from source with the NetBSD support of the
#     three java patches of wip/jcef (OS, JCefAppConfig, SharedMemory) - is staged as a source file of the
#     libraries/jcef package, where patch-libraries_jcef_BUILD.bazel points content_module_jar at it;
#   - the JNA natives: compiled from the JNA source distfile and staged as a source file of the libraries/jna
#     package, where the genrule of patch-libraries_jna_BUILD.bazel merges them into the jna jar (see below).
do-build:
	cd ${WRKDIR}/toml2json-0.0.26 && \
	  ${SETENV} HOME=${WRKDIR}/home ${PREFIX}/bin/cargo build --release
	cd ${WRKSRC}/native/XPlatLauncher && \
	  ${SETENV} HOME=${WRKDIR}/home ${PREFIX}/bin/cargo build --release
	mkdir -p ${WRKSRC}/bin/netbsd/amd64
	${CP} ${WRKSRC}/native/XPlatLauncher/target/release/xplat-launcher \
	  ${WRKSRC}/bin/netbsd/amd64/launcher
	${CP} ${PREFIX}/bin/fsnotifier-static ${WRKSRC}/bin/netbsd/amd64/fsnotifier
	rm -rf ${WRKDIR}/jcef-pack
	mkdir -p ${WRKDIR}/jcef-pack/jcef
	${CP} ${PREFIX}/lib/jcef/libjcef.so ${PREFIX}/lib/jcef/jcef_helper \
	  ${PREFIX}/lib/jcef/cef_server ${WRKDIR}/jcef-pack/jcef/
	cd ${WRKDIR}/jcef-pack && ${TAR} czf ${WRKDIR}/jcef-netbsd-x64.tar.gz jcef
	# The JCEF jar: stage the wip/jcef build (NetBSD-enabled) as a source file of the libraries/jcef package,
	# where patch-libraries_jcef_BUILD.bazel points content_module_jar at it instead of the JetBrains prebuilt.
	mkdir -p ${WRKSRC}/libraries/jcef/netbsd
	${CP} ${PREFIX}/lib/jcef/jcef.jar ${WRKSRC}/libraries/jcef/netbsd/jcef.jar
	# JNA natives: javac -h generates the JNI headers of the JNA classes (the source snapshot ships none), and
	# gmake builds libjnidispatch.so against them and the system libffi. DYNAMIC_LIBFFI=true selects the
	# pkg-config libffi (the snapshot carries no libffi submodule for the static path); JNA_JNI_VERSION overrides
	# the Makefile default - 5.1.0, which ant rewrites at jar build time - with the VERSION_NATIVE the maven jar
	# carries (see the DISTFILES comment); JAVA_INCLUDES points at jbr25, the JDK the IDE runs on. The result is
	# staged as a source file of the libraries/jna package for the genrule of patch-libraries_jna_BUILD.bazel.
	mkdir -p ${WRKDIR}/jna-headers ${WRKDIR}/jna-classes
	/usr/pkg/java/jbr25/bin/javac -h ${WRKDIR}/jna-headers -d ${WRKDIR}/jna-classes \
	  $$(find ${WRKDIR}/jna-${JNA_VERSION}/src -name '*.java')
	${CP} ${WRKDIR}/jna-headers/*.h ${WRKDIR}/jna-${JNA_VERSION}/native/
	cd ${WRKDIR}/jna-${JNA_VERSION}/native && \
	  ${PREFIX}/bin/gmake DYNAMIC_LIBFFI=true JNA_JNI_VERSION=7.0.4 \
	    JAVA_INCLUDES="-I${PREFIX}/java/jbr25/include -I${PREFIX}/java/jbr25/include/bsd" \
	    ../build/native/libjnidispatch.so
	mkdir -p ${WRKSRC}/libraries/jna/netbsd
	${CP} ${WRKDIR}/jna-${JNA_VERSION}/build/native/libjnidispatch.so \
	  ${WRKSRC}/libraries/jna/netbsd/libjnidispatch.so
	# The runtime_env python toolchain (patch-MODULE.bazel) locates the interpreter as `python3` on PATH at action
	# time; the python314 package installs only `python3.14`, so stage that name - hence the explicit
	# --action_env=PATH in the bazel invocation below.
	#
	# common.bazelrc forces --incompatible_strict_action_env, so actions see only explicitly declared
	# environment. PREPEND_PATH puts ${WRKDIR}/.cwrapper/bin first, so the cc toolchain auto-detects the
	# wrapped gcc, whose binary aborts without CWRAPPERS_CONFIG_DIR pointing at ${WRKDIR}/.cwrapper/config
	# (the real compiler and the include/lib transforms live in that config file). Bazel's exec transition
	# (cfg = "exec", actions marked [for tool]) builds its action environment from --host_action_env, not
	# --action_env, so both need an entry for the variable - otherwise the first tool compile of a full
	# //build:idea_community_dist build dies with "CWRAPPERS_CONFIG_DIR is missing from environment".
	# --incompatible_strict_action_env=false is kept so actions can also inherit the server environment
	# (PATH, LD_LIBRARY_PATH) as a safety net; the explicit entries below take precedence over it.
	mkdir -p ${WRKDIR}/pybin
	ln -sf ${PREFIX}/bin/python3.14 ${WRKDIR}/pybin/python3
	cd ${WRKSRC} && \
	${SETENV} HOME=${WRKDIR}/home JAVA_HOME=/usr/pkg/java/openjdk21 \
	  JBR_NETBSD_HOME=${PREFIX}/java/jbr25 \
	  COREUTILS_NETBSD_PREFIX=${PREFIX} \
	  TOML2JSON_NETBSD=${WRKDIR}/toml2json-0.0.26/target/release/toml2json \
	  JCEF_NETBSD_TARBALL=${WRKDIR}/jcef-netbsd-x64.tar.gz \
	  PROTOC_NETBSD=${PREFIX}/bin/protoc \
	  PATH=${WRKDIR}/pybin:${PATH} \
	  ${BZL} --output_user_root=${BAZEL_OUT_ROOT} \
	    --server_javabase=/usr/pkg/java/openjdk21 \
	    build --config=netbsd --lockfile_mode=update \
	      --incompatible_strict_action_env=false \
	      --action_env=PATH=${WRKDIR}/pybin:${PATH} \
	      --action_env=CWRAPPERS_CONFIG_DIR=${WRKDIR}/.cwrapper/config \
	      --host_action_env=PATH=${WRKDIR}/pybin:${PATH} \
	      --host_action_env=CWRAPPERS_CONFIG_DIR=${WRKDIR}/.cwrapper/config \
	      //build:idea_community_dist
	# Render the wrapper script here: the install phase must not run build tools
	# like ${SED}, so do-install copies this pre-rendered file into ${PREFIX}/bin.
	${SED} -e "s|@PREFIX@|${PREFIX}|g" ${FILESDIR}/intellij-ce.sh.in \
	  > ${WRKDIR}/intellij-ce

# do-install stages the composed home tree of //build:idea_community_dist - the `idea_community_dist.dist` output
# of the composer rule, i.e. the IDE home with bin/ (launcher, fsnotifier, vmoptions), lib/, plugins/ and
# product-info.json - into ${PREFIX}/${IDE_DIR}, and writes the wrapper script that pins the JVM to jbr25.
# cquery names the tree artifact; --output=files prints its path RELATIVE TO THE EXECUTION ROOT
# (bazel-out/<mode>/bin/build/idea_community_dist.dist - the workspace itself carries no convenience
# symlinks after extract), so join it onto `bazel info execution_root`.
#
# The cquery invocation must carry the SAME environment as do-build: the NetBSD repository rules
# (PROTOC_NETBSD, JBR_NETBSD_HOME, TOML2JSON_NETBSD, JCEF_NETBSD_TARBALL, COREUTILS_NETBSD_PREFIX)
# read their paths from the environment, and bazel re-evaluates them against the environment of the
# CLIENT that triggers the evaluation - a client without those variables makes the re-fetch fail
# ("PROTOC_NETBSD must be an absolute path...") even though the bazel SERVER was started with them.
do-install:
	DIST_TREE=$$(cd ${WRKSRC} && ${SETENV} HOME=${WRKDIR}/home \
	  JAVA_HOME=/usr/pkg/java/openjdk21 \
	  JBR_NETBSD_HOME=${PREFIX}/java/jbr25 \
	  COREUTILS_NETBSD_PREFIX=${PREFIX} \
	  TOML2JSON_NETBSD=${WRKDIR}/toml2json-0.0.26/target/release/toml2json \
	  JCEF_NETBSD_TARBALL=${WRKDIR}/jcef-netbsd-x64.tar.gz \
	  PROTOC_NETBSD=${PREFIX}/bin/protoc \
	  PATH=${WRKDIR}/pybin:${PATH} \
	  ${BZL} \
	  --output_user_root=${BAZEL_OUT_ROOT} \
	  --server_javabase=/usr/pkg/java/openjdk21 \
	  cquery --config=netbsd --output=files //build:idea_community_dist \
	  | ${GREP} 'idea_community_dist\.dist$$'); \
	${TEST} -n "$$DIST_TREE" || { ${ECHO} "no dist home tree in cquery output" >&2; exit 1; }; \
	case "$$DIST_TREE" in /*) ;; \
	*) EXEC_ROOT=$$(cd ${WRKSRC} && ${SETENV} HOME=${WRKDIR}/home ${BZL} \
	     --output_user_root=${BAZEL_OUT_ROOT} \
	     --server_javabase=/usr/pkg/java/openjdk21 \
	     info execution_root); \
	   DIST_TREE="$$EXEC_ROOT/$$DIST_TREE";; \
	esac; \
	${TEST} -d "$$DIST_TREE" || { ${ECHO} "not a directory: $$DIST_TREE" >&2; exit 1; }; \
	${RM} -rf ${DESTDIR}${PREFIX}/${IDE_DIR}; \
	mkdir -p ${DESTDIR}${PREFIX}/${IDE_DIR}; \
	cd "$$DIST_TREE" && ${PAX} -rw . ${DESTDIR}${PREFIX}/${IDE_DIR}
	# The "Mermaid & Markdown Preview" plugin (distfile above): standard plugin layout,
	# installed into the IDE home's third-party-plugins/ directory, which the runtime
	# directory-scans at startup (the regular plugins/ set is fixed at build time by the
	# generated plugin-classpath.txt, so a post-build copy there is never discovered).
	${RM} -rf ${DESTDIR}${PREFIX}/${IDE_DIR}/third-party-plugins/markdown-preview-plus
	mkdir -p ${DESTDIR}${PREFIX}/${IDE_DIR}/third-party-plugins/markdown-preview-plus
	cd ${WRKDIR}/markdown-preview-plus && ${PAX} -rw . ${DESTDIR}${PREFIX}/${IDE_DIR}/third-party-plugins/markdown-preview-plus
	# sun.awt.UNIXToolkit.dbusInit() has no BSD native implementation (its
	# system_properties.c is Linux-only), and JBR gates the call behind the
	# jbr.dbus.enabled property, which defaults to true on every platform -
	# the AWT toolkit then dies with UnsatisfiedLinkError at startup on
	# NetBSD. Disable the property in the packaged vmoptions (the file ends
	# with a newline, so a plain append keeps the file well-formed).
	${ECHO} "-Djbr.dbus.enabled=false" >> ${DESTDIR}${PREFIX}/${IDE_DIR}/bin/idea64.vmoptions
	# JCEF's NativeServerManager.getServerExe() calls
	# ProcessHandle.current().info().command().get() unguarded; on NetBSD the
	# JBR launcher yields an empty Optional, the .get() throws
	# NoSuchElementException and CefApp.<clinit> fails, breaking every JCEF
	# feature. The ALT_CEF_SERVER_PATH property is consulted before
	# ProcessHandle, so setting it avoids the crash; the path is the real
	# cef_server wip/jcef installs into ${PREFIX}/lib/jcef (the remote-JCEF
	# server binary), which also serves as the fallback server executable when
	# the native bundle path JBCefApp picked is not the one used. The bundled
	# intellij.libraries.jcef jar is the wip/jcef source build
	# (patch-libraries_jcef_BUILD.bazel swaps it in).
	${ECHO} "-DALT_CEF_SERVER_PATH=${PREFIX}/lib/jcef/cef_server" >> ${DESTDIR}${PREFIX}/${IDE_DIR}/bin/idea64.vmoptions
	# In-process (embedded) CEF crashes on NetBSD, so remote JCEF is the only
	# viable mode: JBCefApp spawns the cef_server subprocess (Thrift RPC) that
	# wip/jcef ships in the plugin's native bundle (plugins/jcef/jcef/cef_server,
	# packed from ${PREFIX}/lib/jcef into the jcef_netbsd_x64 tarball above).
	# EAP 271 already defaults the registry key
	# ide.browser.jcef.out-of-process.enabled to true, but the property is set
	# explicitly so the mode never depends on the registry default. CEF
	# resources resolve from ${PREFIX}/lib/cef via the IS_BSD extension of
	# OverrideAssetPath().
	${ECHO} "-Djcef.remote.enabled=true" >> ${DESTDIR}${PREFIX}/${IDE_DIR}/bin/idea64.vmoptions
	${INSTALL_SCRIPT} ${WRKDIR}/intellij-ce ${DESTDIR}${PREFIX}/bin/intellij-ce

.include "../../mk/java-vm.mk"
# The JNA native step of do-build compiles against the jbr25 headers (jni.h,
# include/bsd/jni_md.h). cwrapper rewrites every -I/usr/pkg/... flag to the
# buildlink farm (transform=I:/usr/pkg:<farm>), so jbr25 must be buildlinked
# for those headers to be visible - the same mechanism java-vm.mk uses for the
# openjdk25 boot JDK. The DEPENDS above only covers the runtime side.
.include "../../wip/jbr25/buildlink3.mk"
.include "../../devel/libffi/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
