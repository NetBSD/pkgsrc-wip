# $NetBSD$

VERSION=	0.43.2
DISTNAME=	CPM.cmake-${VERSION}
#KGNAME=	${GITHUB_PROJECT}-${DISTNAME}
PKGNAME=	cpm-cmake-${VERSION}
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=cpm-cmake/}
GITHUB_PROJECT=	CPM.cmake
GITHUB_TAG=	v${VERSION}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/cpm-cmake/CPM.cmake/
COMMENT=	CMake's missing package manager
#LICENSE=	# TODO: (see mk/license.mk)

USE_LANGUAGES=	c c++

NO_BUILD=	yes
NO_ARCH=	yes

PLIST_FILES=	share/cmake/Modules/CPM.cmake

do-install:
	${MKDIR} ${DESTDIR}${PREFIX}/share/cmake/Modules
	${INSTALL_DATA} ${WRKSRC}/cmake/CPM.cmake \
		${DESTDIR}${PREFIX}/share/cmake/Modules/CPM.cmake

.include "../../devel/cmake/build.mk"
.include "../../mk/bsd.pkg.mk"
