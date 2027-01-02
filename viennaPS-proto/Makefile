# $NetBSD$

VERSION=	4.8.0
DISTNAME=	ViennaPS-${VERSION}
PKGNAME=	${GITHUB_PROJECT}-${DISTNAME}
CATEGORIES=	cad
MASTER_SITES=	${MASTER_SITE_GITHUB:=ViennaTools/}
GITHUB_PROJECT=	ViennaPS
GITHUB_TAG=	v${VERSION}
DIST_SUBDIR=	${GITHUB_PROJECT}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/ViennaTools/ViennaPS/
COMMENT=	process simulator
#LICENSE=	# mixed
USE_LANGUAGES+=	c c++

DEPENDS+=     cpm-cmake-[0-9]*:../../wip/cpm-cmake

SUBST_CLASSES+=		prefix
SUBST_STAGE.prefix=	pre-configure
SUBST_FILES.prefix+= 	cmake/cpm.cmake	
SUBST_VARS.prefix=	PREFIX
SUBST_MESSAGE.prefix=	convert PREFIX

# TODO: Extract dependencies from pyproject.toml

#WRKSRC=		${WRKDIR}/ViennaPS-master

.include "../../graphics/vtk/buildlink3.mk"
.include "../../devel/cmake/build.mk"
.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
