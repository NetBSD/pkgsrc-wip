# $NetBSD$

DISTNAME=	jetbrainsruntime
PKGNAME=	jbr25-1.${VERSION}
CATEGORIES=	lang
MASTER_SITES=	${MASTER_SITE_GITHUB:=jetbrains/}
GITHUB_PROJECT=	jetbrainsruntime
GITHUB_TAG=	${SHA}
EXTRACT_SUFX=	.tar.gz
FETCH_USING=	curl

MAINTAINER=	you@NetBSD.org
HOMEPAGE=	https://github.com/jetbrains/jetbrainsruntime
COMMENT=	JetBrains Runtime (JBR) 25 - Java runtime for JetBrains IDEs
LICENSE=	gnu-gpl-v2

# Pin the jbr-release-25.0.2b432.48 release tag (annotated tag -> commit).
# This is the JBR build wip/intellij-ce-git pins for its toolchain downloads
# (build/jbr-toolchains.bzl: JBR_VERSION 25.0.2, JBR_BUILD_VERSION b432.48),
# so the local JDK carries the same API surface the IDE build compiles against
# - e.g. sun.swing.text.GlyphViewAccessor, cherry-picked into JBR 25 on
# 2026-11-25 (JBR-2234/JBR-4006/JBR-4007) and imported by //platform/util:util-ui.
SHA=		fed062663ae572ea2634bc40ba3f874383905e8c
VERSION=	25.0.2

# Main distfile (explicit, since github.mk's DEFAULT_DISTFILES is set after
# bsd.fetch-vars.mk has already evaluated DISTFILES?=).
DISTFILES=	${DISTNAME}-${SHA}${EXTRACT_SUFX}

# The GitHub archive's top-level directory is "JetBrainsRuntime-<sha>",
# not the lowercase GITHUB_PROJECT-based default WRKSRC.
WRKSRC=		${WRKDIR}/JetBrainsRuntime-${SHA}

# Boot JDK: JBR 25 requires boot JDK 24 or 25.
DEPENDS+=	openjdk25-[0-9]*:../../lang/openjdk25

JAVA_NAME=	jbr25
JAVA_HOME=	${PREFIX}/java/${JAVA_NAME}
JAVA_WRAPPERS=	java jar javac jcmd jdb jdeps jfr jimage jinfo jlink \
		jmap jmod jps jrunscript jshell jstack jstat keytool \
		rmiregistry serialver

GNU_CONFIGURE=		yes
GNU_CONFIGURE_STRICT=	no # generates the configure script during the build
USE_GNU_CONFIGURE_HOST=	no
CONFIG_SHELL=		bash
CONFIG_SUB_OVERRIDE+=	make/autoconf/build-aux/config.sub
CONFIG_GUESS_OVERRIDE+=	make/autoconf/build-aux/config.guess
CONFIG_SUB_OVERRIDE+=	make/autoconf/build-aux/autoconf-config.sub
CONFIG_GUESS_OVERRIDE+=	make/autoconf/build-aux/autoconf-config.guess
USE_LANGUAGES=		c c++
USE_TOOLS+=		bash gmake pax sed tar unzip pkg-config autoconf automake
UNLIMIT_RESOURCES=	datasize stacksize virtualsize cputime

# The JDK makefiles are unsafe to use -j; configure controls parallelism.
MAKE_JOBS_METHOD=	manual

BUILDLINK_PASSTHRU_DIRS+=	${ALT_BOOTDIR}
BUILDLINK_PASSTHRU_RPATHDIRS+=	${JAVA_HOME}/lib
BUILDLINK_PASSTHRU_RPATHDIRS+=	${JAVA_HOME}/lib/server

# For alloca() and other gnu extensions
BUILDLINK_TRANSFORM+=	opt:-std=c99:-std=gnu99
BUILDLINK_TRANSFORM+=	opt:-std=c11:-std=gnu11
BUILDLINK_TRANSFORM+=	opt:-std=c++14:-std=gnu++14
BUILDLINK_TRANSFORM+=	opt:-std=c++17:-std=gnu++17

BUILD_OPSYS=		${OPSYS:C/.*BSD/bsd/:S/DragonFly/bsd/:S/SunOS/solaris/:S/Linux/linux/}
BUILD_ARCH=		${MACHINE_ARCH:S/i386/x86/:S/sparc64/sparcv9/:C/^e?arm.*$/arm/}
BUILD_VARIANT=		server
BUILD_DEBUG_LEVEL=	release
BUILDDIR=		${WRKSRC}/build/${BUILD_OPSYS}-${BUILD_ARCH}-${BUILD_VARIANT}-${BUILD_DEBUG_LEVEL}

CONFIGURE_ARGS+=	--openjdk-target=${MACHINE_GNU_PLATFORM}
CONFIGURE_ARGS+=	--with-boot-jdk=${ALT_BOOTDIR}
CONFIGURE_ARGS+=	--with-jmod-compress=zip-1
CONFIGURE_ARGS+=	--with-jvm-variants=${BUILD_VARIANT}
CONFIGURE_ARGS+=	--with-cups-include=${BUILDLINK_PREFIX.libcups}/include
CONFIGURE_ARGS+=	--with-fontconfig-include=${BUILDLINK_PREFIX.fontconfig}/include
CONFIGURE_ARGS+=	--with-freetype=system
CONFIGURE_ARGS+=	--with-freetype-lib=${BUILDLINK_PREFIX.freetype2}/lib
CONFIGURE_ARGS+=	--with-freetype-include=${BUILDLINK_PREFIX.freetype2}/include
CONFIGURE_ARGS+=	--with-jobs=${MAKE_JOBS:U1}
CONFIGURE_ARGS+=	--with-num-cores=${MAKE_JOBS:U1}
CONFIGURE_ARGS+=	--disable-precompiled-headers
CONFIGURE_ARGS+=	--disable-ccache
# NetBSD has no D compiler for the dtrace probe sources; the probes are not
# needed (same as lang/openjdk25).
CONFIGURE_ARGS+=	--enable-dtrace=no
CONFIGURE_ARGS+=	--disable-warnings-as-errors
CONFIGURE_ARGS+=	--with-extra-ldflags="${COMPILER_RPATH_FLAG}${X11BASE}/lib ${COMPILER_RPATH_FLAG}${JAVA_HOME}/lib ${LDFLAGS}"
CONFIGURE_ARGS+=	--with-extra-cflags=${CFLAGS:Q}
CONFIGURE_ARGS+=	--with-extra-cxxflags=${CXXFLAGS:Q}

# Avoid build errors when JAVA_HOME and CLASSPATH are defined by user.
MAKE_ENV+=	JAVA_HOME=
MAKE_ENV+=	CLASSPATH=

# JBR's configure is a wrapper that regenerates the real configure script via
# autoconf.  The pkgsrc tools-dir "autoconf" is a GNU-missing stub, so point
# the wrapper's documented AUTOCONF override at the real autoconf package.
CONFIGURE_ENV+=	AUTOCONF=${PREFIX}/bin/autoconf

.include "../../mk/compiler.mk"

.if !empty(PKGSRC_COMPILER:Mclang)
CONFIGURE_ARGS+=	--with-toolchain-type=clang
_WRAP_EXTRA_ARGS.CC+=	-Wno-format-nonliteral -Wno-sign-compare -Wno-char-subscripts
CWRAPPERS_APPEND.cc+=	-Wno-format-nonliteral -Wno-sign-compare -Wno-char-subscripts
_WRAP_EXTRA_ARGS.CXX+=	-Wno-tautological-undefined-compare
CWRAPPERS_APPEND.cxx+=	-Wno-tautological-undefined-compare
.else
CONFIGURE_ARGS+=	--with-toolchain-type=gcc
.endif

.include "bootstrap.mk"

# The upstream JBR source has no BSD platform layer for java.base (and other
# modules).  Vendor the kqueue-based BSD sources from battleblow's jdk25u fork
# under files/src and copy them into the source tree before building.
# Also vendor make/data/charsetmapping/stdcs-bsd (identical to stdcs-linux):
# without it the charset-mapping gensrc generates only the base charsets and
# java.desktop fails on the missing EUC_CN/GBK/EUC_KR classes.
post-extract:
	cd ${FILESDIR} && ${TAR} -cf - src make/data/charsetmapping/stdcs-bsd | (cd ${WRKSRC} && ${TAR} -xf -)

# patch-..._TimeZone_md.c keeps the battleblow jdk25u fork's FreeBSD
# zoneinfo lookup but expresses its path as the pkgsrc @VARBASE@
# placeholder; substitute it here (SUBST_VARS rewrites @VARBASE@ to
# ${VARBASE}) so the patch does not hard-code the pkgsrc VARBASE.
SUBST_CLASSES+=		varbase
SUBST_STAGE.varbase=	pre-configure
SUBST_MESSAGE.varbase=	Substituting VARBASE in TimeZone_md.c
SUBST_FILES.varbase=	src/java.base/unix/native/libjava/TimeZone_md.c
SUBST_VARS.varbase=	VARBASE

# The JDK image ships hundreds of files (modules, legal/, .debuginfo);
# generate the PLIST from the staged install via `make plist` instead of
# listing them by hand.  work/.PLIST is the generated list; the package
# root PLIST is a copy of it with the RCS header.
PLIST_TYPE=		dynamic

# The buildjdk binaries carry no RPATH (buildjdk-spec.gmk clears
# EXTRA_LDFLAGS), so their libjli.so must be found via LD_LIBRARY_PATH.
# Put the buildjdk's own lib dir first so the build's libraries are
# resolved instead of the boot JDK's versioned ones (which conflict with
# the freshly built libjvm.so); keep the boot JDK lib as fallback for the
# phase before buildjdk/jdk/lib is assembled.
do-build:
	${_ULIMIT_CMD} cd ${WRKSRC} && \
	${SETENV} ${MAKE_ENV} LD_LIBRARY_PATH=${BUILDDIR}/buildjdk/jdk/lib:${ALT_BOOTDIR}/lib ${MAKE_PROGRAM} images

do-install:
	${INSTALL_DATA_DIR} ${DESTDIR}${JAVA_HOME}
	cd ${BUILDDIR}/images/jdk && ${PAX} -rwpp . ${DESTDIR}${JAVA_HOME}/.

# Headers from CUPS are required to build the native implementation of
# sun.print.* which is used by java.awt.print.
BUILDLINK_DEPMETHOD.libcups?=	build
.include "../../fonts/fontconfig/buildlink3.mk"
.include "../../graphics/freetype2/buildlink3.mk"
.include "../../print/libcups/buildlink3.mk"

.include "../../mk/java-env.mk"
.include "../../mk/bsd.pkg.mk"
