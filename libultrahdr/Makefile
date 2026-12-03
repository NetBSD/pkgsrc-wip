# $NetBSD$

DISTNAME=	libultrahdr-2.0.2
CATEGORIES=	graphics
MASTER_SITES=	${MASTER_SITE_GITHUB:=google/}
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/google/libultrahdr/
COMMENT=	Library for Googles Ultra HDR image format
LICENSE=	mit AND apache-2.0

WRKSRC=		${WRKDIR}/${DISTNAME}

USE_TOOLS+=	pkg-config
USE_LANGUAGES=	c c++
TEST_TARGET=	test

USE_CXX_FEATURES+=	c++17

# libheif needs PR 1503 before it can be used
CMAKE_CONFIGURE_ARGS+=	-DUHDR_ENABLE_HEIF:BOOL=FALSE
# building benchmark starts downloads during configure step
CMAKE_CONFIGURE_ARGS+=	-DUHDR_BUILD_BENCHMARK:BOOL=FALSE

CMAKE_CONFIGURE_ARGS+=	-DUHDR_BUILD_DEPS:BOOL=FALSE
CMAKE_CONFIGURE_ARGS+=	-DUHDR_BUILD_TESTS:BOOL=TRUE

PKGCONFIG_OVERRIDE+=	cmake/libuhdr.pc.in

# CMakeLists.txt has some dos line endings in it
pre-patch:
	${TR} -d "\r" < ${WRKSRC}/CMakeLists.txt > ${WRKSRC}/CMakeLists.txt.tr
	${MV} ${WRKSRC}/CMakeLists.txt.tr ${WRKSRC}/CMakeLists.txt

#Conform with licenses
INSTALLATION_DIRS+=	${PREFIX}/share/doc/${PKGBASE}
post-install:
	${INSTALL_DATA} ${WRKSRC}/LICENSE \
		${DESTDIR}${PREFIX}/share/doc/${PKGBASE}
	${INSTALL_DATA} ${WRKSRC}/adobe-hdr-gain-map-license/NOTICE \
		${DESTDIR}${PREFIX}/share/doc/${PKGBASE}


.include "../../devel/cmake/build.mk"
.include "../../devel/googletest/buildlink3.mk"
.include "../../mk/jpeg.buildlink3.mk"
.include "../../mk/pthread.buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
