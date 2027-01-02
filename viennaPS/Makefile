# $NetBSD$

VERSION=	4.8.0
DISTNAME=	ViennaPS-${VERSION}
PKGNAME=	${GITHUB_PROJECT}-${DISTNAME}
CATEGORIES=	cad
MASTER_SITES=	${MASTER_SITE_GITHUB:=ViennaTools/}
GITHUB_PROJECT=	ViennaPS
GITHUB_TAG=	v${VERSION} #IST_SUBDIR=	${GITHUB_PROJECT}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/ViennaTools/ViennaPS/
COMMENT=	Process simulator
#LICENSE=	# mixed

DISTFILES=	${DEFAULT_DISTFILES}

DISTFILES+=	viennaCS-2.1.2.tar.gz
DISTFILES+=	viennaCore-2.4.0.tar.gz
DISTFILES+=	viennaLS-4.5.0.tar.gz
DISTFILES+=	viennaPS-4.8.0.tar.gz
DISTFILES+=	viennaRay-4.5.0.tar.gz
DISTFILES+=	PackageProject.cmake-1.13.0.tar.gz
DISTFILES+=	nanoflann-2.1.1.tar.gz


DEPENDS+=	cpm-cmake-[0-9]*:../../wip/cpm-cmake

SUBST_CLASSES+=		prefix
SUBST_STAGE.prefix=	pre-configure
SUBST_FILES.prefix+=	cmake/cpm.cmake
SUBST_VARS.prefix=	PREFIX
SUBST_MESSAGE.prefix=	convert PREFIX

USE_LANGUAGES+=	c c++

# TODO: Extract dependencies from pyproject.toml

#WRKSRC=		${WRKDIR}/ViennaPS-master

pre-patch:
	${MKDIR} -p			${WRKSRC}/cmake-pkgsrc-build/_deps
	mv ${WRKDIR}/ViennaCS-2.1.2     ${WRKSRC}/cmake-pkgsrc-build/_deps/viennacs-src
	mv ${WRKDIR}/ViennaCore-2.4.0	${WRKSRC}/cmake-pkgsrc-build/_deps/viennacore-src
	mv ${WRKDIR}/ViennaLS-4.5.0	${WRKSRC}/cmake-pkgsrc-build/_deps/viennals-src
#	mv ${WRKDIR}/ViennaPS-4.8.0	${WRKSRC}/cmake-pkgsrc-build/_deps/viennaps-src
	mv ${WRKDIR}/ViennaRay-4.5.0	${WRKSRC}/cmake-pkgsrc-build/_deps/viennaary-src
	mv ${WRKDIR}/PackageProject.cmake-1.13.0	${WRKSRC}/cmake-pkgsrc-build/_deps/packageproject-src
	${MKDIR} -p			${WRKSRC}/cmake-pkgsrc-build/_deps/nanoflann-subbuild
	mv ${WRKDIR}/nanoflann-2.1.1	${WRKSRC}/cmake-pkgsrc-build/_deps/nanoflann-subbuild/nanoflann-src
#
	${CP} /usr/pkg/share/cmake/Modules/CPM.cmake \
		${WRKSRC}/cmake-pkgsrc-build/_deps/viennacore-src/cmake/cpm.cmake

.include "../../graphics/vtk/buildlink3.mk"
.include "../../devel/cmake/build.mk"
.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
