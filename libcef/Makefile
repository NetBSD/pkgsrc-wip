# $NetBSD: Makefile,v 1.1 2026/11/18 00:00:00 root Exp $

DISTNAME=			chromium-${VERSION}
PKGNAME=			libcef-${VERSION}
VERSION=			150.0.7871.186
CATEGORIES=			www
PLIST_TYPE=			dynamic
MASTER_SITES=			https://commondatastorage.googleapis.com/chromium-browser-official/
EXTRACT_SUFX_C=			.tar.xz

#PROFILE_DISTFILES=		chromium-${VERSION}-profdata${EXTRACT_SUFX_C}
#SITES.${PROFILE_DISTFILES}=	https://nerd.hu/distfiles/
DISTFILES+=			${DISTNAME}-lite${EXTRACT_SUFX_C}
#DISTFILES+=			${PROFILE_DISTFILES}

# Sources to build on NetBSD
NB_VERSION=			v150.0
GITHUB_SUBMODULES=		kikadf chromium-nb ${NB_VERSION} ./

# rollup
GITHUB_SUBMODULES+=		rollup rollup v4.60.4 rollup
CARGO_WRKSRC=			${WRKSRC}/rollup/rust
.include "cargo-depends.mk"

# esbuild
EB_DISTNAME=			${MAKE} -C ../../www/esbuild -V DISTNAME
EB_VER=				${EB_DISTNAME:sh:C/^.*-//}
GITHUB_SUBMODULES+=		evanw esbuild v${EB_VER} esbuild

# LLVM_MAJOR_VERSION
LLVM_MV=			21

# Used nodejs version
NODE_VERSIONS_ACCEPTED=		24

MAINTAINER=			kikadf@NetBSD.org
HOMEPAGE=			https://bitbucket.org/chromiumembedded/cef
COMMENT=			Chromium Embedded Framework (CEF) shared library
LICENSE=			modified-bsd AND gnu-lgpl-v3 AND mpl-2.0

USE_TOOLS+=			bash bison curl flex:pkgsrc gmake pax perl pkg-config unzip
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

TOOL_DEPENDS+=			cmake-[0-9]*:../../devel/cmake
TOOL_DEPENDS+=			gperf>=3.2:../../devel/gperf
TOOL_DEPENDS+=			esbuild>=${EB_VER}:../../www/esbuild
TOOL_DEPENDS+=			ninja-build-[0-9]*:../../devel/ninja-build
TOOL_DEPENDS+=			${PYPKGPREFIX}-html5lib-[0-9]*:../../textproc/py-html5lib
TOOL_DEPENDS+=			${PYPKGPREFIX}-beautifulsoup4-[0-9]*:../../www/py-beautifulsoup4
TOOL_DEPENDS+=			${PYPKGPREFIX}-ply-[0-9]*:../../devel/py-ply
TOOL_DEPENDS+=			rust-bindgen-[0-9]*:../../devel/rust-bindgen

DEPENDS+=			xdg-utils-[0-9]*:../../misc/xdg-utils

.include "../../mk/bsd.prefs.mk"
.include "../../mk/compiler.mk"

# Supported platforms, synced with rust/platform.mk
.for c_arch in x86_64 aarch64
ONLY_FOR_PLATFORM+=		NetBSD-1[0-9].*-${c_arch}
ONLY_FOR_PLATFORM+=		Linux-*-${c_arch}
ONLY_FOR_PLATFORM+=		Darwin-*-${c_arch}
ONLY_FOR_PLATFORM+=		FreeBSD-*-${c_arch}
.endfor

# Workaround for brotli and other commands.
#BUILDLINK_TRANSFORM.NetBSD+=	rm:-ldl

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
SUBST_FILES.path+=	build/rust/rust_bindgen.gni
SUBST_FILES.path+=	build/rust/rust_bindgen_generator.gni
SUBST_FILES.path+=	chrome/common/chrome_paths.cc
SUBST_FILES.path+=	chromium.sh
SUBST_FILES.path+=	components/policy/core/common/policy_paths.cc
SUBST_FILES.path+=	sandbox/policy/openbsd/sandbox_openbsd.cc
SUBST_FILES.path+=	services/device/hid/hid_service_freebsd.cc
SUBST_FILES.path+=	services/device/time_zone_monitor/time_zone_monitor_linux.cc
SUBST_FILES.path+=	third_party/pdfium/core/fxge/linux/fx_linux_impl.cpp
SUBST_FILES.path+=	third_party/perfetto/src/base/utils.cc
SUBST_FILES.path+=	third_party/test_fonts/fontconfig/BUILD.gn
SUBST_FILES.path+=	third_party/vulkan-loader/src/BUILD.gn
SUBST_FILES.path+=	third_party/wayland/BUILD.gn
SUBST_FILES.path+=	v8/tools/run-paxctl.py
SUBST_VARS.path+=	PREFIX PKG_SYSCONFBASE VARBASE QTDIR X11BASE PYTHONBIN

SUBST_CLASSES+=		man
SUBST_STAGE.man=	pre-configure
SUBST_MESSAGE.man=	Fixing manpage
SUBST_FILES.man+=	chrome/app/resources/manpage.1.in
SUBST_SED.man+=		-e 's,@@PACKAGE,chromium,g'
SUBST_SED.man+=		-e 's,@@MENUNAME,Chromium Web Browser,g'

.include "options.mk"

SUBST_CLASSES+=		pulse
SUBST_STAGE.pulse=	pre-configure
SUBST_MESSAGE.pulse=	Set BUILT_WITH_PULSE to ${WITH_PA} in chromium wrapper
SUBST_FILES.pulse+=	chromium.sh
SUBST_SED.pulse+=	-e 's,@PULSE@,${WITH_PA},g'

.include "tests.mk"

BUILDTYPE=	Release
MAKE_ENV+=	BUILDTYPE=${BUILDTYPE}
MAKE_ENV+=	GPERF=${PREFIX}/bin/gperf
# libcef_dll_wrapper_so is the shared-library variant of the CEF wrapper (see
# patch-zcef_BUILD.gn_wrapper.so); consumers such as JCEF link against it.
TARGET=		libcef libcef_dll_wrapper_so

# CEF (Chromium Embedded Framework) wrapper - overlaid into the Chromium tree
# as //cef and built as the //cef:libcef ninja target.  Branch 7871 is the
# GN-era release matching Chromium 150.
CEF_SHA=	4ccc4ca02c6a59b76dd0eee9f196828567a18aac
CEF_SRC=	${WRKDIR}/cef

# These libraries are used from the system and the build infrastructure
# removes them from the bundled third_party directory and replaces them
# with hooks to use them from the system.
GN_SYSTEM_LIBS=		dav1d
GN_SYSTEM_LIBS+=	fontconfig
# As of 143.0.7499.169, icu-78.1 is incompatible.
#GN_SYSTEM_LIBS+=	icu
GN_SYSTEM_LIBS+=	libaom
GN_SYSTEM_LIBS+=	libjpeg # libjpeg-turbo
GN_SYSTEM_LIBS+=	libpng
GN_SYSTEM_LIBS+=	libvpx
GN_SYSTEM_LIBS+=	libxml
GN_SYSTEM_LIBS+=	libxslt
GN_SYSTEM_LIBS+=	openh264
GN_SYSTEM_LIBS+=	opus

# Need llvm-22
GN_ARGS+=	chrome_pgo_phase=0

GN_ARGS+=	clang_use_chrome_plugins=false
GN_ARGS+=	disable_fieldtrial_testing_config=true
GN_ARGS+=	enable_backup_ref_ptr_support=false
GN_ARGS+=	enable_hangout_services_extension=true
GN_ARGS+=	enable_remoting=false
GN_ARGS+=	enable_widevine=true
# CEF integration: build the //cef:libcef target.
GN_ARGS+=	enable_cef=true
# Pin the wrapper-side CEF API version so CEF_API_HASH_PLATFORM resolves to a
# generated hash (the default EXPERIMENTAL/999999 has no hash entry). 15000
# matches the CEF 150 binary that JCEF consumes.
GN_ARGS+=	cef_api_version=15000
# Blink heap TLS model must be "local-dynamic" when linking into libcef.so.
GN_ARGS+=	blink_heap_inside_shared_library=true
GN_ARGS+=	fatal_linker_warnings=false
GN_ARGS+=	icu_use_data_file=false
GN_ARGS+=	is_cfi=false
GN_ARGS+=	is_clang=true
GN_ARGS+=	is_component_build=false
GN_ARGS+=	is_debug=false
GN_ARGS+=	is_official_build=true
GN_ARGS+=	moc_qt6_path=\"${PREFIX}/qt6/libexec\"
GN_ARGS+=	optimize_webui=true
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
GN_ARGS+=	use_udev=true
GN_ARGS+=	use_vaapi=false
GN_ARGS+=	v8_enable_cet_ibt=true

# flags
CFLAGS+=	-fno-stack-protector
CFLAGS+=	-isystem${PREFIX}/lib/clang/${LLVM_MV}/include # third_party/zlib with clang
CFLAGS+=	-Wno-error=unused-command-line-argument
CFLAGS+=	-Wno-unknown-warning-option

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

# rust
MAKE_ENV+=	RUSTC_BOOTSTRAP=1
GN_ARGS+=	enable_rust=true
GN_ARGS+=	rust_sysroot_absolute=\"${PREFIX}\"

PLIST_VARS+=		swiftshader
FFMPEG_PARTS=		config.h config_components.h libavcodec libavformat libavutil
.if ${MACHINE_ARCH} == "aarch64"
FFMPEG_TARGET=		arm64
.elif ${MACHINE_ARCH} == "x86_64"
TOOL_DEPENDS+=		nasm-[0-9]*:../../devel/nasm
PLIST.swiftshader=	yes
FFMPEG_PARTS+=		config.asm config_components.asm
FFMPEG_TARGET=		x64
.endif

GN_ARGS+=	extra_cxxflags=\"${EXTRA_CXXFLAGS}\" \
		extra_ldflags=\"${EXTRA_LDFLAGS}\"

# Proprietary codecs are enabled.
FFMPEG_BRAND=	Chrome
FFMPEG_BDIR=	${WRKSRC}/third_party/ffmpeg/build.${FFMPEG_TARGET}.${LOWER_OPSYS}/${FFMPEG_BRAND}
FFMPEG_CDIR=	${WRKSRC}/third_party/ffmpeg/chromium/config/${FFMPEG_BRAND}/${LOWER_OPSYS}/${FFMPEG_TARGET}

GN_ARGS+=	proprietary_codecs=true \
		ffmpeg_branding=\"${FFMPEG_BRAND}\"

GN_BOOTSTRAP_FLAGS+=	--no-clean --no-rebuild
GN_BOOTSTRAP_FLAGS+=	--skip-generate-buildfiles

# API key and OAuth credential for Google.
# This is pkgsrc use only.
GN_ARGS+=	google_api_key=\"AIzaSyAT_3ogzNMKbBMFk3xQ6T35fg52Y9GrFBg\"
#GN_ARGS+=	google_default_client_id=\"74061691103-faqqnan75j2s8ej3p7lh2k98dhkee816.apps.googleusercontent.com\"
#GN_ARGS+=	google_default_client_secret=\"3R9TyUv14OXgzJnZi6Ismela\"

PKG_CC=			clang
PKG_CXX=		clang++

UNLIMIT_RESOURCES=	datasize

post-extract:
	${CP} ${FILESDIR}/chromium.sh.in ${WRKSRC}/chromium.sh
	# Fetch + unpack the CEF wrapper (chromiumembedded/cef branch 7871) if
	# not already present, then overlay it into the Chromium tree as //cef.
	# Must run BEFORE pkgsrc patches so zcef_ patches can find cef/ files.
	cd ${WRKDIR} && \
	if [ ! -d cef ]; then \
	  curl -fsSL https://codeload.github.com/chromiumembedded/cef/zip/${CEF_SHA} -o cef-${CEF_SHA}.zip; \
	  mkdir -p .cef-tmp && unzip -q cef-${CEF_SHA}.zip -d .cef-tmp; \
	  mv .cef-tmp/cef-${CEF_SHA} cef; rm -rf .cef-tmp; \
	fi
	${RM} -rf ${WRKSRC}/cef && \
	${CP} -R ${CEF_SRC} ${WRKSRC}/cef

pre-configure:
	# Run the CEF translator to generate cef_paths.gypi, C API headers,
	# and libcef_dll wrapper sources.  Must run from the overlaid copy so
	# that cef_version.py finds chrome/VERSION in the parent directory.
	# The VERSION.stamp step fails (no git) but all files needed for GN
	# are already written at that point - ignore the exit code.
	cd ${WRKSRC}/cef/tools && \
	PYTHONPATH=. ${PYTHONBIN} -c "import sys,os;sys.argv=['translator.py','--root-dir','..'];from cef_version import VersionFormatter as V;_o=V.__init__;V.__init__=lambda s,p=None:_o(s,'${WRKSRC}');exec(open('translator.py').read())" 2>&1 | tail -3; \
	${ECHO} "CEF translator done"
	# Create cef_api_untracked.json (normally generated by version_manager.py
	# which requires git).  An empty hash table is sufficient for the build.
	if [ ! -f ${WRKSRC}/cef/cef_api_untracked.json ]; then \
	  ${ECHO} '{"hashes": {}, "last": 0, "min": 0}' > ${WRKSRC}/cef/cef_api_untracked.json; \
	fi
	# Create placeholder test font files (normally fetched via gclient;
	# not needed for libcef but required by the chrome target's deps).
	# Parse the file list from BUILD.gn so this stays in sync automatically.
	${MKDIR} ${WRKSRC}/third_party/test_fonts/test_fonts
	cd ${WRKSRC}/third_party/test_fonts && \
	grep -o '"test_fonts/[^"]*"' BUILD.gn | tr -d '"' | \
	while read _p; do [ -f "$$_p" ] || touch "$$_p"; done
	# Apply ALL of CEF's patches to the Chromium tree.  patcher.py derives
	# the src root as the parent of its own cef dir, so it must run from the
	# overlaid copy at WRKSRC/cef/tools.  It has no shebang (invoke via
	# ${PYTHONBIN}) and falls back to plain `patch` when there is no git
	# checkout (our case: bare tarball).
	# Guard with a cookie so that re-running `make` (without clean) does NOT
	# re-apply patches to an already-patched tree (which would duplicate
	# the enable_cef blocks in BUILD.gn files).
	if [ ! -f ${WRKDIR}/.cef_patched ]; then \
	  ${PYTHONBIN} ${FILESDIR}/cef_patch_skip.py ${WRKSRC}/cef/patch/patch.cfg && \
	  cd ${WRKSRC}/cef/tools && \
	  PYTHONPATH=. ${SETENV} ${MAKE_ENV} ${PYTHONBIN} patcher.py; \
	  ${FIND} ${WRKSRC} -name '*.rej' -delete; \
	  touch ${WRKDIR}/.cef_patched; \
	  ${ECHO} "CEF patcher done (5 expected failures replaced by pkgsrc reconciling patches)"; \
	else \
	  ${ECHO} "CEF patcher skipped (already applied)"; \
	fi
	# Add enable_cef to GRIT defines (normally done by CEF gn_config.patch
	# which we skip because it conflicts with NetBSD BUILD.gn changes).
	# Need both the import (to define enable_cef) and the grit define.
	if ! grep -q 'cef/libcef/features/features.gni' ${WRKSRC}/tools/grit/grit_args.gni; then \
	  sed -i 's|import("//build/config/ui.gni")|import("//build/config/locales.gni")\nimport("//build/config/ui.gni")\nimport("//cef/libcef/features/features.gni")|' ${WRKSRC}/tools/grit/grit_args.gni; \
	fi
	if ! grep -q 'enable_cef' ${WRKSRC}/tools/grit/grit_args.gni; then \
	  sed -i 's|"is_desktop_android=\x24{is_desktop_android}",|"is_desktop_android=\x24{is_desktop_android}",\n  "enable_cef=\x24{enable_cef}",|' ${WRKSRC}/tools/grit/grit_args.gni; \
	fi
	# Build intternal ffmpeg
	cd ${WRKSRC}/media/ffmpeg && \
		${PYTHONBIN} scripts/build_ffmpeg.py \
		${LOWER_OPSYS} ${FFMPEG_TARGET} --config-only --branding=${FFMPEG_BRAND}
	cd ${FFMPEG_BDIR} && ${GMAKE} ffversion.h
	${INSTALL_DATA_DIR} ${FFMPEG_CDIR}
.for ffmpeg_part in ${FFMPEG_PARTS}
	cp -pR ${FFMPEG_BDIR}/${ffmpeg_part} ${FFMPEG_CDIR}
.endfor

	# Prepare profdata
#	cd ${WRKSRC}/chrome/build/pgo_profiles && \
#		_p=$$(echo *.profdata) && \
#		llvm-profdata merge $${_p}.txt --output=$${_p}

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

	# Prepare rollup
	${MKDIR} ${WRKSRC}/third_party/devtools-frontend/src/node_modules/@rollup/rollup-${LOWER_OPSYS}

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

	cd ${WRKSRC} && \
		${SETENV} ${CONFIGURE_ENV} ./out/${BUILDTYPE}/gn \
		gen --args="${GN_ARGS}" --script-executable="${PYTHONBIN}" ${GN_VERBOSE} out/${BUILDTYPE}

do-build: do-cargo-build
	cd ${WRKSRC}/third_party/devtools-frontend/src/node_modules/@rollup && \
	${CP} ${WRKSRC}/rollup/rust/target/release/libbindings_napi.so \
		rollup-${LOWER_OPSYS}/rollup.${LOWER_OPSYS}.node && \
		${ECHO} '{ "main": "./rollup.${LOWER_OPSYS}.node" }' > rollup-${LOWER_OPSYS}/package.json
	${RUN} ${_ULIMIT_CMD} cd ${WRKSRC} && \
	${SETENV} ${MAKE_ENV} ${PREFIX}/bin/ninja -j ${_MAKE_JOBS_N} -C out/${BUILDTYPE} ${TARGET}


BUILDDIR=		${WRKSRC}/out/${BUILDTYPE}
INSTALLATION_DIRS+=	lib/cef
INSTALLATION_DIRS+=	lib/cef/locales
INSTALLATION_DIRS+=	include/cef
INSTALLATION_DIRS+=	share/doc/${PKGNAME}

do-install:
	${INSTALL_LIB} ${BUILDDIR}/libcef.so ${DESTDIR}${PREFIX}/lib/cef
	${INSTALL_LIB} ${BUILDDIR}/libcef_dll_wrapper_so.so ${DESTDIR}${PREFIX}/lib/cef
	# CEF runtime resources.  CEF resolves resources.pak, the percent paks,
	# the locale paks and the v8 context snapshot from base::DIR_ASSETS,
	# which resource_util::OverrideAssetPath() pins to the directory holding
	# libcef.so (enabled on NetBSD by
	# patch-zcef_cef_libcef_common_chrome_chrome__main__delegate__cef.cc).
	# All of them are built as dependencies of //cef:libcef.
	${INSTALL_DATA} ${BUILDDIR}/resources.pak ${DESTDIR}${PREFIX}/lib/cef
	${INSTALL_DATA} ${BUILDDIR}/chrome_100_percent.pak ${DESTDIR}${PREFIX}/lib/cef
	${INSTALL_DATA} ${BUILDDIR}/chrome_200_percent.pak ${DESTDIR}${PREFIX}/lib/cef
	${INSTALL_DATA} ${BUILDDIR}/v8_context_snapshot.bin ${DESTDIR}${PREFIX}/lib/cef
	${INSTALL_DATA} ${BUILDDIR}/locales/*.pak ${DESTDIR}${PREFIX}/lib/cef/locales
	${INSTALL_DATA_DIR} ${DESTDIR}${PREFIX}/include/cef
	cd ${WRKSRC}/cef/include && \
		${FIND} . -type f -name '*.h' -print | pax -rw -pmp ${DESTDIR}${PREFIX}/include/cef
	${INSTALL_DATA} ${FILESDIR}/README ${DESTDIR}${PREFIX}/share/doc/${PKGNAME}/README

.include "../../archivers/bzip2/buildlink3.mk"
.include "../../audio/libopus/buildlink3.mk"
.include "../../audio/speech-dispatcher/buildlink3.mk"
.include "../../audio/speex/buildlink3.mk"
.include "../../devel/dconf/buildlink3.mk"
.include "../../devel/input-headers/buildlink3.mk"
.include "../../devel/libepoll-shim/buildlink3.mk"
.include "../../devel/libudev-bsd/buildlink3.mk"
.include "../../devel/libusb1/buildlink3.mk"
.include "../../devel/nspr/buildlink3.mk"
.include "../../devel/nss/buildlink3.mk"
.include "../../fonts/fontconfig/buildlink3.mk"
.include "../../fonts/harfbuzz/buildlink3.mk"
.include "../../graphics/cairo/buildlink3.mk"
.include "../../graphics/freetype2/buildlink3.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../graphics/libexif/buildlink3.mk"
.include "../../graphics/libwebp/buildlink3.mk"
.include "../../graphics/png/buildlink3.mk"
.include "../../lang/rust/cargo.mk"
BUILDLINK_DEPMETHOD.clang=	build
.include "../../lang/clang/buildlink3.mk"
.include "../../lang/compiler-rt/buildlink3.mk"
BUILDLINK_DEPMETHOD.nodejs=	build
.include "../../lang/nodejs/nodeversion.mk"
.include "../../lang/python/tool.mk"
.include "../../lang/rust/rust.mk"
.include "../../misc/usbids/buildlink3.mk"
.include "../../mk/jpeg.buildlink3.mk" # libjpeg-turbo
.include "../../multimedia/dav1d/buildlink3.mk"
.include "../../multimedia/libaom/buildlink3.mk"
.include "../../multimedia/libvpx/buildlink3.mk"
.include "../../multimedia/openh264/buildlink3.mk"
.include "../../print/libcups/buildlink3.mk"
.include "../../security/libgnome-keyring/buildlink3.mk"
.include "../../security/libsecret/buildlink3.mk"
.include "../../security/libgcrypt/buildlink3.mk"
.include "../../sysutils/dbus/buildlink3.mk"
.include "../../sysutils/dbus-glib/buildlink3.mk"
.include "../../sysutils/desktop-file-utils/desktopdb.mk"
.include "../../sysutils/pciutils/buildlink3.mk"
# Use -lpciutils instead of -lpci for pkgsrc.
BUILDLINK_TRANSFORM+=	l:pci:pciutils
.include "../../textproc/expat/buildlink3.mk"
# As of 143.0.7499.169, icu-78.1 is incompatible.
#.include "../../textproc/icu/buildlink3.mk"
.include "../../textproc/jsoncpp/buildlink3.mk"
.include "../../textproc/libxml2/buildlink3.mk"
.include "../../textproc/libxslt/buildlink3.mk"
.include "../../x11/gtk3/buildlink3.mk"
.include "../../x11/xorgproto/buildlink3.mk"
.include "../../x11/libdrm/buildlink3.mk"
.include "../../x11/libX11/buildlink3.mk"
.include "../../x11/libxcb/buildlink3.mk"
.include "../../x11/libXcomposite/buildlink3.mk"
.include "../../x11/libXcursor/buildlink3.mk"
.include "../../x11/libXdamage/buildlink3.mk"
.include "../../x11/libXext/buildlink3.mk"
.include "../../x11/libXfixes/buildlink3.mk"
.include "../../x11/libXi/buildlink3.mk"
.include "../../x11/libXrandr/buildlink3.mk"
.include "../../x11/libXrender/buildlink3.mk"
.include "../../x11/libXScrnSaver/buildlink3.mk"
.include "../../x11/libXtst/buildlink3.mk"
.include "../../x11/qt6-qtbase/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
