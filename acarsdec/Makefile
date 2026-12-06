# $NetBSD$

DISTNAME=	acarsdec-4.7
CATEGORIES=	ham
MASTER_SITES=	${MASTER_SITE_GITHUB:=f00b4r0/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/f00b4r0/acarsdec/
COMMENT=	ACARS SDR decoder
LICENSE=	gnu-gpl-v2

USE_TOOLS+=	pkg-config

CMAKE_CONFIGURE_ARGS+=	-DAIRSPY=OFF
CMAKE_CONFIGURE_ARGS+=	-DALSA=OFF
CMAKE_CONFIGURE_ARGS+=	-DCJSON=OFF
CMAKE_CONFIGURE_ARGS+=	-DLIBACARS=ON
CMAKE_CONFIGURE_ARGS+=	-DMQTT=OFF
CMAKE_CONFIGURE_ARGS+=	-DRTLSDR=ON
CMAKE_CONFIGURE_ARGS+=	-DSDRPLAY=OFF
CMAKE_CONFIGURE_ARGS+=	-DSNDFILE=OFF
CMAKE_CONFIGURE_ARGS+=	-DSOAPYSDR=OFF

post-install:
	${INSTALL_DATA_DIR} ${DESTDIR}${PREFIX}/share/doc/acarsdec
	${INSTALL_DATA} ${WRKSRC}/README.md ${DESTDIR}${PREFIX}/share/doc/acarsdec

.include "../../devel/cmake/build.mk"
.include "../../ham/rtl-sdr/buildlink3.mk"
.include "../../wip/libacars/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
