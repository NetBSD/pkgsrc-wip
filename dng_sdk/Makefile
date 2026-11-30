# $NetBSD$

DISTNAME=	dng_1.7.1_2802
PKGNAME=	${GITHUB_PROJECT}-${DISTNAME:S/dng_//:S/_/./}
CATEGORIES=	graphics
MASTER_SITES=	${MASTER_SITE_GITHUB:=hfiguiere/}
GITHUB_PROJECT=	dng_sdk
GITHUB_TAG=	3a31897afe53aad5f15854eba0f04bab77cc4f82

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/hfiguiere/dng_sdk/
COMMENT=	Adobe DNG SDK with meson build system
#LICENSE=	unclear

USE_TOOLS+=	pkg-config
USE_LANGUAGES=	c c++

INSTALLATION_DIRS=	bin include

post-install:
	${INSTALL_PROGRAM} ${WRKSRC}/output/dng_sdk/source/dng_validate ${DESTDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/dng_sdk/source/*.h ${DESTDIR}${PREFIX}/include
	${INSTALL_DATA} ${WRKSRC}/dng_sdk/projects/meson/RawEnvironment.h ${DESTDIR}${PREFIX}/include

.include "../../devel/meson/build.mk"
.include "../../graphics/libjxl/buildlink3.mk"
.include "../../textproc/expat/buildlink3.mk"
.include "../../mk/jpeg.buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
