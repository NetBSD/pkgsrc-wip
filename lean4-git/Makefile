# $NetBSD: Makefile,v 1.8 2026/08/21 12:55:48 wiz Exp $

DISTNAME=		lean4-4.38.0
CATEGORIES=		math
MASTER_SITES=		${MASTER_SITE_GITHUB:=leanprover/}
#GITHUB_TAG=		v${PKGVERSION_NOREV}
GIT_REPO=		https://github.com/leanprover/lean4
GIT_REVISION=		1382035de9691d28d2811becb1fe5542b28411bc
.if empty(GIT_REVISION)
PKG_FAIL_REASON+=	"GIT_REVISION must be set"
.endif
PKGREVISION=		20261213

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://lean-lang.org/
#HOMEPAGE=	https://github.com/leanprover/lean4/
COMMENT=	Programming language for theorem proving
LICENSE=	apache-2.0

DEPENDS+=	leantar-[0-9]*:../../math/leantar
DEPENDS+=	cadical>=3:../../math/cadical3

USE_LANGUAGES=	c c++
USE_TOOLS+=	bash:run gmake pkg-config

USE_CXX_FEATURES=	c++20

# needed for stage0 tools that are called during build and installation
MAKE_ENV+=	LD_LIBRARY_PATH=${WRKSRC}/${CMAKE_BUILD_DIR}/stage0/lib/lean:${WRKSRC}/${CMAKE_BUILD_DIR}/stage0/lib
INSTALL_ENV+=	LD_LIBRARY_PATH=${WRKSRC}/${CMAKE_BUILD_DIR}/stage0/lib/lean:${WRKSRC}/${CMAKE_BUILD_DIR}/stage0/lib

INSTALLATION_DIRS+=	share/lean4

CMAKE_CONFIGURE_ARGS+=	-DUSE_MIMALLOC=no
# stage0/stage1 options need to be passed explicitly
CMAKE_CONFIGURE_ARGS+=	-DSTAGE0_CMAKE_PREFIX_PATH=${BUILDLINK_DIR}
CMAKE_CONFIGURE_ARGS+=	-DSTAGE1_CMAKE_INSTALL_PREFIX=${PREFIX}
# don't install these binaries, they are dependencies
CMAKE_CONFIGURE_ARGS+=	-DSTAGE1_INSTALL_CADICAL=OFF
CMAKE_CONFIGURE_ARGS+=	-DSTAGE1_INSTALL_LEANTAR=OFF

# Use the packaged cadical and leantar rather than cloning or downloading
# them during the build, where network access is not permitted.  CMake only
# skips its own cadical fetch when all three of these are set.
CMAKE_CONFIGURE_ARGS+=	-DCADICAL=${PREFIX}/bin/cadical
CMAKE_CONFIGURE_ARGS+=	-DCADICAL_LIB=${WRKDIR}/cadical/lib/libcadical.a
CMAKE_CONFIGURE_ARGS+=	-DCADICAL_INCLUDE_DIR=${WRKDIR}/cadical/include
CMAKE_CONFIGURE_ARGS+=	-DLEANTAR=${PREFIX}/bin/leantar

# cadical3 has no buildlink3.mk, so the compiler wrapper rewrites
# -I${PREFIX}/include to ${BUILDLINK_DIR}/include, where cadical.hpp is not
# present.  Stage the header and static library under ${WRKDIR}, which the
# wrapper leaves untouched.
pre-configure:
	${MKDIR} ${WRKDIR}/cadical/include ${WRKDIR}/cadical/lib
	${CP} ${PREFIX}/include/cadical.hpp ${WRKDIR}/cadical/include/
	${CP} ${PREFIX}/lib/libcadical.a ${WRKDIR}/cadical/lib/

# LDFLAGS from environment are ignored
CMAKE_CONFIGURE_ARGS+=	-DTOOLCHAIN_SHARED_LINKER_FLAGS=${LDFLAGS:Q}

LDFLAGS+=	${COMPILER_RPATH_FLAG}${PREFIX}/lib/lean

REPLACE_BASH+=	src/bin/leanmake
REPLACE_BASH+=	stage0/src/bin/leanmake

# The C++ standard library on NetBSD resolves _Unwind_Resume from libgcc_s,
# and the clang driver does not add it when linking with -lstdc++.
.include "../../mk/bsd.prefs.mk"
LEANC_EXTRA_LINKER_FLAGS=
.if ${OPSYS} == "NetBSD"
LEANC_EXTRA_LINKER_FLAGS=	, \"-lgcc_s\"
.endif

# avoid pkgsrc cwrapper cc in installed file
SUBST_CLASSES+=		cc
SUBST_FILES.cc+=	src/Leanc.lean
SUBST_FILES.cc+=	src/lake/Lake/Build/Common.lean
SUBST_SED.cc+=		-e "s,@LEANC_CC@,${CC},"
SUBST_SED.cc+=		-e "s!@LINKER_FLAGS@!\"${COMPILER_RPATH_FLAG}${PREFIX}/lib\", \"${COMPILER_RPATH_FLAG}${PREFIX}/lib/lean\"${LEANC_EXTRA_LINKER_FLAGS}!"
SUBST_STAGE.cc=		pre-configure
SUBST_MESSAGE.cc=	Setting compiler path.

# CMakeLists.txt: "Only makefile generators are supported"
CMAKE_GENERATORS_INCOMPATIBLE=	ninja

post-install:
	${MV} ${DESTDIR}${PREFIX}/LICENSE* ${DESTDIR}${PREFIX}/share/lean4
	${CHMOD} a+x ${DESTDIR}${PREFIX}/lib/lean/*.so

.include "../../wip/mk/git-package.mk"
.include "../../devel/cmake/build.mk"
.include "../../devel/libuv/buildlink3.mk"
BUILDLINK_API_DEPENDS.gmp+=	gmp>=5.0.5
.include "../../devel/gmp/buildlink3.mk"
.include "../../security/openssl/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
