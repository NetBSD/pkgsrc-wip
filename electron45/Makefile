# $NetBSD$

DISTNAME=			${ELECTRON}-${ELECTRON_VER}
CATEGORIES=			devel
MASTER_SITES=			${MASTER_SITE_GITHUB:=electron/}
GITHUB_PROJECT=			electron
GITHUB_TAG=			v${PKGVERSION_NOREV}
EXTRACT_SUFX_C=			.tar.xz

CHROMIUM_DISTFILE=		chromium-${CHROMIUM_VERSION}-pkgsrc${EXTRACT_SUFX_C}
MASTER_SITES+=			${MASTER_SITE_GITHUB:=kikadf/}chromium-tarballs/releases/download/${CHROMIUM_VERSION}/
NODE_MODULES=			${ELECTRON}-node_modules-${ELECTRON_VER}.tar.gz
MASTER_SITES+=			https://distfiles.borderland.hu/
DISTFILES+=			${CHROMIUM_DISTFILE}
DISTFILES+=			${NODE_MODULES}
DISTFILES+=			${DEFAULT_DISTFILES}

# See ${WRKSRC}/electron/DEPS for versions
CHROMIUM_VERSION=		156.0.8078.159
AUDIOIO_VERSION=		154.0
EB_DISTNAME=			${MAKE} -C ../../www/esbuild -V DISTNAME
ESBUILD_VERSION=		${EB_DISTNAME:sh:C/^.*-//}
NODE_VERSION=			24.24.0
TS_VERSION=			7.0.2
NAN_VERSION=			675cefebca42410733da8a454c8d9391fcebfbc2
SQUIRREL_VERSION=		fffea30e4a339a7f7d69a3391314b72548d209bd
REACTIVEOBJC_VERSION=		74ab5baccc6f7202c8ac69a8d1e152c29dc1ea76
MANTLE_VERSION=			2a8e2123a3931038179ee06105c9e6ec336b12ea
SPARKLE_VERSION=		79bc9e872948e47877e76f194cb0c8e0412b0b90
LLVM_VERSION=			${MAKE} -C ../../lang/llvm -V LLVM_VERSION
LLVM_MV=			${LLVM_VERSION:sh:C/\..*//}
ROLLDOWN_VERSION=		1.2.8

GITHUB_SUBMODULES=		kikadf chromium-nb v${AUDIOIO_VERSION} pkgsrc/chromium-nb
GITHUB_SUBMODULES+=		nodejs node v${NODE_VERSION} pkgsrc/electron_node
GITHUB_SUBMODULES+=		nodejs nan ${NAN_VERSION} pkgsrc/nan
GITHUB_SUBMODULES+=		Squirrel Squirrel.Mac ${SQUIRREL_VERSION} pkgsrc/squirrel.mac
GITHUB_SUBMODULES+=		ReactiveCocoa ReactiveObjC ${REACTIVEOBJC_VERSION} pkgsrc/squirrel.mac/vendor/ReactiveObjC
GITHUB_SUBMODULES+=		Mantle Mantle ${MANTLE_VERSION} pkgsrc/squirrel.mac/vendor/Mantle
GITHUB_SUBMODULES+=		evanw esbuild v${ESBUILD_VERSION} pkgsrc/esbuild
GITHUB_SUBMODULES+=		microsoft TypeScript v${TS_VERSION} pkgsrc/typescript
GITHUB_SUBMODULES+=		sparkle-project Sparkle ${SPARKLE_VERSION} pkgsrc/squirrel.mac/vendor/Sparkle

# Set own EXTRACT_ONLY before go-module.mk:
# go-module.mk sets EXTRACT_ONLY?= ${DEFAULT_DISTFILES} ${GO_MODULE_EXTRACT},
# DEFAULT_DISTFILES uses EXTRACT_SUFX=.tar.gz, which breaks chromium extract.
EXTRACT_ONLY=			${DEFAULT_DISTFILES}
EXTRACT_ONLY+=			${CHROMIUM_DISTFILE}
EXTRACT_ONLY+=			${_GITHUB_DEFAULT_DISTFILES}
EXTRACT_ONLY+=			${NODE_MODULES}

MAINTAINER=			kikadf@NetBSD.org
HOMEPAGE=			https://electronjs.org/
COMMENT=			Build cross-platform desktop apps with JavaScript, HTML, and CSS
LICENSE=			modified-bsd AND gnu-lgpl-v3 AND mpl-2.0 AND mit

USE_TOOLS+=			bash bison flex:pkgsrc gmake pax perl pkg-config patch
TOOLS_PLATFORM.flex=		# override the platform definition to use pkgsrc's flex.
USE_LANGUAGES=			c c++

CHECK_PORTABILITY_SKIP+=	docs/website/site/for-testers/bug-reporting-guidelines/hanging-tabs/crash-with-gdb
CHECK_PORTABILITY_SKIP+=	remoting/host/installer/mac/Scripts/remoting_preflight.sh
CHECK_PORTABILITY_SKIP+=	remoting/host/installer/mac/Scripts/remoting_postflight.sh
CHECK_PORTABILITY_SKIP+=	remoting/host/installer/mac/tools/ksregister.sh
CHECK_PORTABILITY_SKIP+=	remoting/host/installer/mac/tools/ksunregister.sh
CHECK_PORTABILITY_SKIP+=	remoting/tools/get_mac_crd_version.sh
CHECK_PORTABILITY_SKIP+=	remoting/tools/register_local_nm_hosts.sh
CHECK_PORTABILITY_SKIP+=	remoting/tools/set_android_flags.sh
CHECK_PORTABILITY_SKIP+=	third_party/dawn/third_party/directx-shader-compiler/src/utils/buildit/build_llvm
CHECK_PORTABILITY_SKIP+=	third_party/sqlite/src/configure
CHECK_PORTABILITY_SKIP+=	third_party/protobuf/post_process_dist.sh
CHECK_PORTABILITY_SKIP+=	third_party/ffmpeg/configure
CHECK_PORTABILITY_SKIP+=	third_party/flatbuffers/src/tests/KotlinTest.sh
CHECK_PORTABILITY_SKIP+=	third_party/fontconfig/src/.gitlab-ci/fedora-cross.sh
CHECK_PORTABILITY_SKIP+=	third_party/litert/src/tflite/swift/docsgen/TensorFlowLiteSwift/scripts/download_frameworks.sh
CHECK_PORTABILITY_SKIP+=	third_party/llvm/flang/tools/f18/flang.sh.in
CHECK_PORTABILITY_SKIP+=	third_party/nearby/src/embedded/build.sh
CHECK_PORTABILITY_SKIP+=	third_party/openscreen/src/third_party/protobuf/src/google/protobuf/compiler/zip_output_unittest.sh
CHECK_PORTABILITY_SKIP+=	third_party/protobuf/post_process_dist.sh
CHECK_PORTABILITY_SKIP+=	third_party/protobuf/src/google/protobuf/compiler/zip_output_unittest.sh
CHECK_PORTABILITY_SKIP+=	third_party/rust-src/vendor/libdbus-sys-0.2.5/vendor/dbus/tools/cmake-format
CHECK_PORTABILITY_SKIP+=	third_party/rust-toolchain/lib/rustlib/src/rust/vendor/libdbus-sys-0.2.5/vendor/dbus/tools/cmake-format
CHECK_PORTABILITY_SKIP+=	third_party/sqlite/src/configure
CHECK_PORTABILITY_SKIP+=	third_party/tflite/src/tensorflow/lite/swift/docsgen/TensorFlowLiteSwift/scripts/download_frameworks.sh
CHECK_PORTABILITY_SKIP+=	third_party/xdg-utils/scripts/xdg-terminal
CHECK_PORTABILITY_SKIP+=	third_party/xdg-utils/scripts/xdg-terminal.in
CHECK_PORTABILITY_SKIP+=	tools/perf/cli_tools/android/record-hardware-events
CHECK_PORTABILITY_SKIP+=	v8/tools/cppgc/export_to_github.sh
CHECK_PORTABILITY_SKIP+=	v8/tools/cppgc/test_cmake.sh
CHECK_PORTABILITY_SKIP+=	v8/tools/profiling/run-llprof.sh
CHECK_PORTABILITY_SKIP+=	v8/tools/run-llprof.sh
CHECK_PORTABILITY_SKIP+=	third_party/electron_node/deps/v8/tools/profiling/run-llprof.sh

TOOL_DEPENDS+=			cmake-[0-9]*:../../devel/cmake
TOOL_DEPENDS+=			git-base-[0-9]*:../../devel/git-base
TOOL_DEPENDS+=			gperf>=3.0.1:../../devel/gperf
TOOL_DEPENDS+=			esbuild>=${ESBUILD_VERSION}:../../www/esbuild
TOOL_DEPENDS+=			nasm-[0-9]*:../../devel/nasm
TOOL_DEPENDS+=			ninja-build-[0-9]*:../../devel/ninja-build
TOOL_DEPENDS+=			${PYPKGPREFIX}-html5lib-[0-9]*:../../textproc/py-html5lib
TOOL_DEPENDS+=			${PYPKGPREFIX}-beautifulsoup4-[0-9]*:../../www/py-beautifulsoup4
TOOL_DEPENDS+=			${PYPKGPREFIX}-ply-[0-9]*:../../devel/py-ply
TOOL_DEPENDS+=			rust-bindgen-[0-9]*:../../devel/rust-bindgen
TOOL_DEPENDS+=			yarn-[0-9]*:../../devel/yarn

DEPENDS+=			xdg-utils-[0-9]*:../../misc/xdg-utils

.include "electron.mk"
.include "../../mk/compiler.mk"

.include "../../mk/dlopen.buildlink3.mk"
BUILDLINK_TRANSFORM+=		opt:-ldl:${BUILDLINK_LDADD.dl:Q}

# Let to chromium use the -Wl,-z,relro flag
BUILDLINK_TRANSFORM+=		rm:-Wl,-zrelro

# Do not use alloca(3) in libc.
BUILDLINK_TRANSFORM+=		opt:-std=c11:-std=gnu11
BUILDLINK_TRANSFORM+=		opt:-std=c99:-std=gnu99
BUILDLINK_TRANSFORM+=		opt:-std=c++14:-std=gnu++14
BUILDLINK_TRANSFORM+=		opt:-std=c++17:-std=gnu++17
BUILDLINK_TRANSFORM+=		opt:-std=c++20:-std=gnu++20

REPLACE_BASH=		chrome/tools/build/linux/chrome-wrapper
FILES_SUBST+=		PYTHONBIN=${PYTHONBIN:Q}

SUBST_CLASSES+=		path
SUBST_STAGE.path=	pre-configure
SUBST_MESSAGE.path=	Fixing pathes
SUBST_FILES.path+=	base/base_paths_posix.cc
SUBST_FILES.path+=	base/process/process_handle_openbsd.cc
SUBST_FILES.path+=	build/config/rust.gni
SUBST_FILES.path+=	build/linux/strip_binary.gni
SUBST_FILES.path+=	build/gn_run_binary.py
SUBST_FILES.path+=	build/rust/rust_bindgen.gni
SUBST_FILES.path+=	build/rust/rust_bindgen_generator.gni
SUBST_FILES.path+=	chrome/common/chrome_paths.cc
SUBST_FILES.path+=	components/policy/core/common/policy_paths.cc
SUBST_FILES.path+=	sandbox/policy/openbsd/sandbox_openbsd.cc
SUBST_FILES.path+=	services/device/hid/hid_service_freebsd.cc
SUBST_FILES.path+=	services/device/time_zone_monitor/time_zone_monitor_linux.cc
SUBST_FILES.path+=	third_party/blink/renderer/build/scripts/run_with_pythonpath.py
SUBST_FILES.path+=	electron/spec/api-app.spec.ts
SUBST_FILES.path+=	third_party/electron_node/tools/generate_config_gypi.py
SUBST_FILES.path+=	third_party/perfetto/src/base/utils.cc
SUBST_FILES.path+=	third_party/test_fonts/fontconfig/BUILD.gn
SUBST_FILES.path+=	third_party/vulkan-loader/src/BUILD.gn
SUBST_FILES.path+=	third_party/wayland/BUILD.gn
SUBST_FILES.path+=	tools/protoc_wrapper/protoc_wrapper.py
SUBST_FILES.path+=	v8/tools/run.py
SUBST_FILES.path+=	v8/tools/run-paxctl.py
SUBST_FILES.path+=	v8/BUILD.gn
SUBST_VARS.path+=	PREFIX PKG_SYSCONFBASE VARBASE QTDIR X11BASE PYTHONBIN
SUBST_VARS.path+=	WRKSRC SH LLVM_MV

# go (third_party/dawn)
SUBST_CLASSES+=		go
SUBST_STAGE.go=		pre-configure
SUBST_MESSAGE.go=	Set path of go executable
SUBST_FILES.go+=	third_party/dawn/tools/generate-sources-gn.py
SUBST_SED.go+=		-e 's,@GOBIN@,${GO},g'

.if ${OPSYS} == "NetBSD"
TOOL_DEPENDS+=		node-rolldown>=${ROLLDOWN_VERSION}:../../wip/node-rolldown

SUBST_CLASSES+=		rolldown
SUBST_STAGE.rolldown=	pre-configure
SUBST_MESSAGE.rolldown=	Adding NetBSD to the rolldown binding loader
SUBST_FILES.rolldown=	electron/node_modules/rolldown/dist/shared/binding-*.mjs
SUBST_SED.rolldown=	-e 's,freebsd,netbsd,g'
SUBST_SED.rolldown+=	-e 's,FreeBSD,NetBSD,g'
.endif

.include "options.mk"

BUILDTYPE=	Release
MAKE_ENV+=	BUILDTYPE=${BUILDTYPE}
MAKE_ENV+=	GPERF=${PREFIX}/bin/gperf
TARGET=		electron electron:node_headers
#TARGET+=	chromedriver
TARGET+=	licenses version

# These libraries are used from the system and the build infrastructure
# removes them from the bundled third_party directory and replaces them
# with hooks to use them from the system.
GN_SYSTEM_LIBS=		dav1d
GN_SYSTEM_LIBS+=	fontconfig
#GN_SYSTEM_LIBS+=	icu
GN_SYSTEM_LIBS+=	libaom
GN_SYSTEM_LIBS+=	libjpeg # libjpeg-turbo
GN_SYSTEM_LIBS+=	libpng
GN_SYSTEM_LIBS+=	libvpx
GN_SYSTEM_LIBS+=	libxml
GN_SYSTEM_LIBS+=	libxslt
GN_SYSTEM_LIBS+=	openh264
GN_SYSTEM_LIBS+=	opus

GN_ARGS+=	chrome_pgo_phase=0
GN_ARGS+=	clang_use_chrome_plugins=false
GN_ARGS+=	disable_fieldtrial_testing_config=true
GN_ARGS+=	enable_backup_ref_ptr_support=false
GN_ARGS+=	enable_hangout_services_extension=true
GN_ARGS+=	enable_remoting=false
GN_ARGS+=	enable_resource_allowlist_generation=false
GN_ARGS+=	fatal_linker_warnings=false
GN_ARGS+=	icu_use_data_file=false
GN_ARGS+=	is_cfi=false
GN_ARGS+=	is_clang=true
GN_ARGS+=	is_component_build=false
GN_ARGS+=	is_debug=false
GN_ARGS+=	is_official_build=true
GN_ARGS+=	moc_qt6_path="${PREFIX}/qt6/libexec"
GN_ARGS+=	optimize_webui=true
GN_ARGS+=	override_electron_version="${ELECTRON_VER}"
GN_ARGS+=	thin_lto_enable_optimizations=true
GN_ARGS+=	treat_warnings_as_errors=false
GN_ARGS+=	use_allocator_shim=false
GN_ARGS+=	use_cups=true
GN_ARGS+=	use_custom_libcxx=true
GN_ARGS+=	use_custom_libunwind=true
GN_ARGS+=	use_kerberos=false
GN_ARGS+=	use_lld=false
GN_ARGS+=	use_partition_alloc=true
GN_ARGS+=	use_partition_alloc_as_malloc=false
GN_ARGS+=	use_qt5=false
GN_ARGS+=	use_qt6=true
GN_ARGS+=	use_sndio=false
GN_ARGS+=	use_sysroot=false
GN_ARGS+=	use_system_freetype=true
GN_ARGS+=	use_system_harfbuzz=true
GN_ARGS+=	use_system_libdrm=true
GN_ARGS+=	use_system_libjpeg=true #libjpeg-turbo
GN_ARGS+=	use_thin_lto=false
GN_ARGS+=	use_typescript_go=false
GN_ARGS+=	use_udev=true
GN_ARGS+=	use_vaapi=false
GN_ARGS+=	v8_enable_cet_ibt=true
GN_ARGS+=	v8_metagen_libclang_so="${PREFIX}/lib/libclang.so"
GN_ARGS+=	v8_metagen_libclang_bindings_dir="${PREFIX}/${PYSITELIB}"
GN_ARGS+=	v8_builtins_profiling_log_file=""

# flags
CFLAGS+=	-fno-stack-protector
CFLAGS+=	-isystem${PREFIX}/lib/clang/${LLVM_MV}/include # third_party/zlib with clang
CFLAGS+=	-Wno-error=unused-command-line-argument
CFLAGS+=	-Wno-unknown-warning-option
CFLAGS+=	-I${PREFIX}/include/node

EXTRA_LDFLAGS=	-L${PREFIX}/lib \
		-L${X11BASE}/lib \
		${COMPILER_RPATH_FLAG}${PREFIX}/lib \
		${COMPILER_RPATH_FLAG}${PREFIX}/lib/nspr \
		${COMPILER_RPATH_FLAG}${PREFIX}/lib/nss \
		${COMPILER_RPATH_FLAG}${X11BASE}/lib
EXTRA_CXXFLAGS=	-Wno-unknown-warning-option \
		-I${BUILDLINK_DIR}/include \
		-I${BUILDLINK_DIR}/include/libepoll-shim \
		-I${BUILDLINK_DIR}/include/glib \
		-I${BUILDLINK_DIR}/include/nss

# V8 fingerprint
V8_FINGERPRINT_CMD=	${CAT} ${WRKSRC}/electron/patches/v8/.patches \
			${WRKSRC}/electron/patches/v8/*.patch 2>/dev/null | \
			sha256 | ${CUT} -c 1-16
V8_EMBEDDER_STRING=	-electron.${V8_FINGERPRINT_CMD:sh}
CONFIGURE_ENV+=		ELECTRON_V8_EMBEDDER_STRING=${V8_EMBEDDER_STRING}
MAKE_ENV+=		ELECTRON_V8_EMBEDDER_STRING=${V8_EMBEDDER_STRING}

# LC_C_LOCALE
.if ${OPSYS} == "NetBSD"
EXTRA_CXXFLAGS+=	-D_NETBSD_SOURCE
.endif

# rust
MAKE_ENV+=	RUSTC_BOOTSTRAP=1
GN_ARGS+=	enable_rust=true
GN_ARGS+=	rust_sysroot_absolute="${PREFIX}"

FFMPEG_PARTS=		config.h config_components.h libavcodec libavformat libavutil
.if ${MACHINE_ARCH} == "aarch64"
FFMPEG_TARGET=		arm64
.elif ${MACHINE_ARCH} == "x86_64"
TOOL_DEPENDS+=		nasm-[0-9]*:../../devel/nasm
FFMPEG_PARTS+=		config.asm config_components.asm
FFMPEG_TARGET=		x64
.endif

GN_ARGS+=	extra_cxxflags="${EXTRA_CXXFLAGS}" \
		extra_ldflags="${EXTRA_LDFLAGS}"

# Proprietary codecs are enabled.
FFMPEG_BRAND=	Chrome
FFMPEG_BDIR=	${WRKSRC}/third_party/ffmpeg/build.${FFMPEG_TARGET}.${LOWER_OPSYS}/${FFMPEG_BRAND}
FFMPEG_CDIR=	${WRKSRC}/third_party/ffmpeg/chromium/config/${FFMPEG_BRAND}/${LOWER_OPSYS}/${FFMPEG_TARGET}

GN_ARGS+=	proprietary_codecs=true \
		ffmpeg_branding="${FFMPEG_BRAND}"

GN_BOOTSTRAP_FLAGS+=	--no-clean --no-rebuild
GN_BOOTSTRAP_FLAGS+=	--skip-generate-buildfiles

# API key and OAuth credential for Google.
# This is pkgsrc use only.
#GN_ARGS+=	google_api_key=\"AIzaSyAT_3ogzNMKbBMFk3xQ6T35fg52Y9GrFBg\"

PLIST_SUBST+=		ELECTRONBASE=${PKGBASE}
PLIST_SUBST+=		ELECTRON_MAJOR=${ELECTRON_MAJOR}
PRINT_PLIST_AWK+=	{ gsub(/^lib\/${PKGBASE}\//, "lib/$${ELECTRONBASE}/"); }
PRINT_PLIST_AWK+=	{ gsub(/^bin\/electron${ELECTRON_MAJOR}/, "bin/electron$${ELECTRON_MAJOR}"); }

NOT_PAX_MPROTECT_SAFE+=	lib/${PKGBASE}/electron

PKG_CC=			clang
PKG_CXX=		clang++

UNLIMIT_RESOURCES=	datasize

.if defined(ELECTRON_MAINTAINER)
# Steps to generate node modules cache tarball for electron:
# 0) Define ELECTRON_MAINTAINER variable
# 1) Update electron version in electron.mk
# 2) make clean
# 3) make cache-tarball
# 4) Copy/upload the node modules tarball from WRKDIR to distfiles/url
# 5) make makesum
# 6) make clean package

.  if make(cache-tarball)
DISTFILES=		${DEFAULT_DISTFILES}
.  endif

# For create yarn cache tarball
USE_TOOLS+=		bsdtar mtree sed gzip

.PHONY: cache-tarball
cache-tarball: makesum
	${MKDIR} ${WRKDIR}/electron-tmp/${ELECTRON}-node_modules-${ELECTRON_VER}
	${TOOLS_PATH.bsdtar} -zxf ${DISTDIR}/${DISTNAME}.tar.gz \
		--strip-components=1 -C ${WRKDIR}/electron-tmp
	cd ${WRKDIR}/electron-tmp && ${SETENV} \
		HOME=${WRKDIR}/.home XDG_CACHE_HOME=${WRKDIR}/.cache \
		YARN_GLOBAL_FOLDER=${WRKDIR}/.home/.yarn-global \
		YARN_CACHE_FOLDER=${WRKDIR}/electron-tmp/${ELECTRON}-node_modules-${ELECTRON_VER} \
		YARN_ENABLE_GLOBAL_CACHE=false \
		YARN_ENABLE_TELEMETRY=0 \
		YARN_ENABLE_SCRIPTS=false \
		yarn install --immutable --mode=skip-build
	cd ${WRKDIR}/electron-tmp && ${SETENV} \
		${TOOLS_PATH.mtree} -cbnSp "${ELECTRON}-node_modules-${ELECTRON_VER}" | \
		${TOOLS_PATH.mtree} -C | ${SED} \
		-e 's:time=[0-9.]*:time=61171200.000000000:' \
		-e 's:\([gu]id\)=[0-9]*:\1=0:g' \
		-e 's:mode=\([0-9]\)7[0-9][0-9]:mode=\1755:' \
		-e 's:mode=\([0-9]\)6[0-9][0-9]:mode=\1644:' \
		-e 's:flags=.*:flags=none:' \
		-e "s:^\.:./${ELECTRON}-node_modules-${ELECTRON_VER}:" > \
		"${ELECTRON}-node_modules-${ELECTRON_VER}.mtree"
	cd ${WRKDIR}/electron-tmp && \
		${TOOLS_PATH.bsdtar} -cf - "@${ELECTRON}-node_modules-${ELECTRON_VER}.mtree" | \
		${TOOLS_PATH.gzip} -9n > ${WRKDIR}/${ELECTRON}-node_modules-${ELECTRON_VER}.tar.gz
.endif

post-extract:
	# Make source tree
	${MV} ${WRKSRC} ${WRKDIR}/temp
	${MV} ${WRKDIR}/chromium-${CHROMIUM_VERSION} ${WRKSRC}
	cd ${WRKDIR}/temp/pkgsrc/chromium-nb && \
		${FIND} . -type f -print | pax -rw -pmp ${WRKSRC}
	${MV} ${WRKDIR}/temp/pkgsrc/electron_node ${WRKSRC}/third_party/electron_node
	${MV} ${WRKDIR}/temp/pkgsrc/nan ${WRKSRC}/third_party/nan
	${MV} ${WRKDIR}/temp/pkgsrc/squirrel.mac ${WRKSRC}/third_party/squirrel.mac
	${MV} ${WRKDIR}/temp/pkgsrc/typescript ${WRKSRC}/typescript
	${MV} ${WRKDIR}/temp/pkgsrc/esbuild ${WRKSRC}/esbuild
	${MV} ${WRKDIR}/temp ${WRKSRC}/electron

	# Install node modules for electron
	${SED} -i.bak '/.*prepare.*husky.*/d' ${WRKSRC}/electron/package.json
	cd ${WRKSRC}/electron && ${SETENV} \
		HOME=${WRKDIR}/.home XDG_CACHE_HOME=${WRKDIR}/.cache \
		YARN_GLOBAL_FOLDER=${WRKDIR}/.home/.yarn-global \
		YARN_CACHE_FOLDER=${WRKDIR}/${ELECTRON}-node_modules-${ELECTRON_VER} \
		YARN_ENABLE_GLOBAL_CACHE=false YARN_ENABLE_NETWORK=0 \
		YARN_ENABLE_TELEMETRY=0 YARN_ENABLE_PROGRESS_BARS=0 \
		yarn install --immutable --immutable-cache --mode=skip-build

	# Apply electron patches
	cd ${WRKSRC} && \
		${SH} ${FILESDIR}/apply-electron-patches.sh

post-patch:
	patch -d ${WRKSRC}/typescript/tsc/internal/bundled/libs -Ep2 < \
		${WRKSRC}/third_party/typescript/linux-amd64/3pp/patches/typescript_native_preview.patch

pre-configure:
	# Prepare node modules for electron
	cd ${WRKSRC}/electron && ${SETENV} ${MAKE_ENV} \
		HOME=${WRKDIR}/.home XDG_CACHE_HOME=${WRKDIR}/.cache \
		YARN_GLOBAL_FOLDER=${WRKDIR}/.home/.yarn-global \
		YARN_CACHE_FOLDER=${WRKDIR}/${ELECTRON}-node_modules-${ELECTRON_VER} \
		YARN_ENABLE_GLOBAL_CACHE=false YARN_ENABLE_NETWORK=0 \
		YARN_ENABLE_TELEMETRY=0 YARN_ENABLE_PROGRESS_BARS=0 \
		npm_config_nodedir=${PREFIX} SENTRYCLI_SKIP_DOWNLOAD=1 \
		yarn rebuild

	# Prepare internal ffmpeg
	cd ${WRKSRC}/media/ffmpeg && \
		${PYTHONBIN} scripts/build_ffmpeg.py \
		${LOWER_OPSYS} ${FFMPEG_TARGET} --config-only --branding=${FFMPEG_BRAND}
	cd ${FFMPEG_BDIR} && ${GMAKE} ffversion.h
	${INSTALL_DATA_DIR} ${FFMPEG_CDIR}
.for ffmpeg_part in ${FFMPEG_PARTS}
	cp -pR ${FFMPEG_BDIR}/${ffmpeg_part} ${FFMPEG_CDIR}
.endfor

	# Prepare rust-toolchain
	${MKDIR} ${WRKSRC}/third_party/rust-toolchain/bin
	${LN} -sf ${PREFIX}/bin/rustc \
		${WRKSRC}/third_party/rust-toolchain/bin/rustc

	# Prepare gperf
	${LN} -sf ${PREFIX}/bin/gperf \
		${WRKSRC}/third_party/gperf/cipd/bin/gperf

	# Prepare nodejs
	${MKDIR} ${WRKSRC}/third_party/node/${LOWER_OPSYS}/node-${LOWER_OPSYS}/bin
	${LN} -sf ${PREFIX}/bin/node \
		${WRKSRC}/third_party/node/${LOWER_OPSYS}/node-${LOWER_OPSYS}/bin/node

	# Prepare esbuild
	${LN} -sf ${PREFIX}/bin/esbuild \
		${WRKSRC}/third_party/devtools-frontend/src/third_party/esbuild/esbuild

	# Prepare rolldown
.if ${OPSYS} == "NetBSD"
	${CP} ${PREFIX}/lib/rolldown/rolldown-binding.netbsd-${MACHINE_ARCH:S/aarch64/arm64/:S/x86_64/x64/}.node \
		${WRKSRC}/electron/node_modules/rolldown/dist/shared
.endif

do-configure:
	${RUN} cd ${WRKSRC}/esbuild && \
		${WRKSRC}/third_party/node/${LOWER_OPSYS}/node-${LOWER_OPSYS}/bin/node scripts/esbuild.js \
		${WRKSRC}/third_party/devtools-frontend/src/third_party/esbuild/esbuild --neutral
	${RM} -rf ${WRKSRC}/third_party/devtools-frontend/src/node_modules/esbuild
	${LN} -sf ${WRKSRC}/esbuild/npm/esbuild \
		${WRKSRC}/third_party/devtools-frontend/src/node_modules/esbuild

	cd ${WRKSRC} && \
		${SETENV} ${MAKE_ENV} ${PYTHONBIN} ./build/linux/unbundle/replace_gn_files.py \
		--system-libraries ${GN_SYSTEM_LIBS} || ${FALSE}

	cd ${WRKSRC}/tools/gn && \
		${SETENV} ${MAKE_ENV} ${PYTHONBIN} bootstrap/bootstrap.py ${GN_BOOTSTRAP_FLAGS}

	${LN} -sf ${WRKSRC}/out/${BUILDTYPE}/gn ${WRKSRC}/buildtools/linux64/gn
	cd ${WRKSRC} && \
		${SETENV} ${CONFIGURE_ENV} ./out/${BUILDTYPE}/gn \
		gen --args='import("//electron/build/args/${GN_FILE}") ${GN_ARGS}' \
		--script-executable="${PYTHONBIN}" ${GN_VERBOSE} out/${BUILDTYPE}

do-build:
	${RUN} cd ${WRKSRC}/typescript/tsc && ${_ULIMIT_CMD} ${PKGSRC_SETENV} ${MAKE_ENV} \
		${GO} telemetry off >/dev/null 2>&1 || ${TRUE}
	${RUN} cd ${WRKSRC}/typescript/tsc && ${_ULIMIT_CMD} ${PKGSRC_SETENV} ${MAKE_ENV} \
		${GO} build -v -p ${_MAKE_JOBS_N} ./cmd/tsgo && \
		${LN} -sf ${WRKSRC}/typescript/tsc/tsgo \
		${WRKSRC}/third_party/typescript/linux-amd64/src/lib/tsc
	${RUN} ${_ULIMIT_CMD} cd ${WRKSRC} && \
	${SETENV} ${MAKE_ENV} ${PREFIX}/bin/ninja -j ${_MAKE_JOBS_N} -C out/${BUILDTYPE} ${TARGET}


BUILDDIR=		${WRKSRC}/out/${BUILDTYPE}
INSTALLATION_DIRS+=	lib/${PKGBASE}
INSTALLATION_DIRS+=	bin

ELECTRON_LIBS+=		libEGL.so
ELECTRON_LIBS+=		libGLESv2.so
ELECTRON_LIBS+=		libVkICD_mock_icd.so
ELECTRON_LIBS+=		libffmpeg.so
.if ${MACHINE_ARCH} != "aarch64"
ELECTRON_LIBS+=		libvk_swiftshader.so
ELECTRON_LIBS+=		vk_swiftshader_icd.json
.endif

do-install:
.for i in electron mksnapshot v8_context_snapshot_generator
	${INSTALL_PROGRAM} ${BUILDDIR}/${i} ${DESTDIR}${PREFIX}/lib/${PKGBASE}
.endfor
	${LN} -s ${PREFIX}/lib/${PKGBASE}/electron ${DESTDIR}${PREFIX}/bin/${PKGBASE}
	#${INSTALL_PROGRAM} ${BUILDDIR}/chromedriver.unstripped  ${DESTDIR}${PREFIX}/lib/${PKGBASE}/chromedriver
.for i in ${ELECTRON_LIBS}
	${INSTALL_LIB} ${BUILDDIR}/${i} ${DESTDIR}${PREFIX}/lib/${PKGBASE}
.endfor
	${INSTALL_LIB} ${BUILDDIR}/libvulkan.so.1 ${DESTDIR}${PREFIX}/lib/${PKGBASE}/libvulkan.so
	${INSTALL_DATA} ${BUILDDIR}/*.pak ${DESTDIR}${PREFIX}/lib/${PKGBASE}
.for i in locales resources gen/electron/buildflags gen/v8/embedded.S gen/electron/tsc
	cd ${WRKSRC}/out/${BUILDTYPE} && \
		${FIND} ${i} -type f -print | pax -rw -pmp ${DESTDIR}${PREFIX}/lib/${PKGBASE}
.endfor
	cd ${WRKSRC}/out/${BUILDTYPE}/gen && \
		${FIND} node_headers -type f -print | pax -rw -pmp ${DESTDIR}${PREFIX}/lib/${PKGBASE}
.for f in snapshot_blob.bin v8_context_snapshot.bin LICENSE LICENSES.chromium.html version
	${INSTALL_DATA} ${BUILDDIR}/${f} ${DESTDIR}${PREFIX}/lib/${PKGBASE}
.endfor

BUILDLINK_DEPMETHOD.clang=	build
.include "../../lang/clang/buildlink3.mk"
.include "go-modules.mk"
.include "../../lang/go/go-module.mk"
#.include "../../lang/rust/cargo.mk"
.include "../../sysutils/desktop-file-utils/desktopdb.mk"
.include "../../mk/bsd.pkg.mk"
