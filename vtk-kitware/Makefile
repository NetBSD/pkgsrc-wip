# $NetBSD$

DISTNAME=	master
PKGNAME=	${GITHUB_PROJECT}-${DISTNAME}
CATEGORIES=	graphics
MASTER_SITES=	${MASTER_SITE_GITHUB:=Kitware/}
GITHUB_PROJECT=	VTK
GITHUB_TAG=	refs/heads/master
EXTRACT_SUFX=	.zip
DIST_SUBDIR=	${GITHUB_PROJECT}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/Kitware/VTK/
COMMENT=	Visualization Took kit by kitware
#LICENSE=	too many files ?

WRKSRC=			${WRKDIR}/VTK-master
USE_TOOLS+=		pkg-config
USE_LANGUAGES=		c c++
PTHREAD_TYPE=		none
BUILDLINK_TRANSFORM+=	rm:-ldl

PKGCONFIG_OVERRIDE+=	ThirdParty/viskores/vtkviskores/viskores/config/viskores.pc.in

SUBST_CLASSES+=			pthread_self
SUBST_STAGE.pthread_self=	post-configure
SUBST_FILES.pthread_self+=	ThirdParty/loguru/vtkloguru/loguru.cpp
SUBST_FILES.pthread_self+=	ThirdParty/viskores/vtkviskores/viskores/viskores/interop/testing/UnitTestFancyTransferGLUT.cxx
SUBST_FILES.pthread_self+=	ThirdParty/viskores/vtkviskores/viskores/viskores/interop/testing/UnitTestTransferGLUT.cxx
SUBST_SED.pthread_self=		-e 's/(pthread_self())/(reinterpret_cast<uintptr_t>(pthread_self()))/'
SUBST_MESSAGE.pthread_self=	Linux to *BSD conversion

#LDFLAGS+=	-l ${DESTDIR}

.include "../../mk/dlopen.buildlink3.mk"
.include "../../mk/pthread.buildlink3.mk"
.include "../../devel/cmake/build.mk"
.include "../../mk/bsd.pkg.mk"
