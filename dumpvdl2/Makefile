# $NetBSD$

DISTNAME=	dumpvdl2-2.7.0
CATEGORIES=	ham
MASTER_SITES=	${MASTER_SITE_GITHUB:=szpajder/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/szpajder/dumpvdl2/
COMMENT=	VDL Mode 2 message decoder and protocol analyzer
LICENSE=	gnu-gpl-v3

USE_TOOLS+=	pkg-config

# Needed for sincosf(3)
CFLAGS.NetBSD+=	-D_NETBSD_SOURCE

CMAKE_CONFIGURE_ARGS+=	-DRTLSDR=TRUE
CMAKE_CONFIGURE_ARGS+=	-DMIRISDR=FALSE
CMAKE_CONFIGURE_ARGS+=	-DSDRPLAY=FALSE
CMAKE_CONFIGURE_ARGS+=	-DSOAPYSDR=FALSE
CMAKE_CONFIGURE_ARGS+=	-DSQLITE=FALSE
CMAKE_CONFIGURE_ARGS+=	-DETSY_STATSD=FALSE
CMAKE_CONFIGURE_ARGS+=	-DRAW_BINARY_FORMAT=FALSE
CMAKE_CONFIGURE_ARGS+=	-DZMQ=FALSE

post-install:
	${INSTALL_DATA_DIR} ${DESTDIR}${PREFIX}/share/doc/dumpvdl2
	${INSTALL_DATA} ${WRKSRC}/README.md ${DESTDIR}${PREFIX}/share/doc/dumpvdl2
	${INSTALL_DATA} ${WRKSRC}/doc/FILTERING_EXAMPLES.md ${DESTDIR}${PREFIX}/share/doc/dumpvdl2

.include "../../devel/cmake/build.mk"
.include "../../devel/glib2/buildlink3.mk"
.include "../../ham/rtl-sdr/buildlink3.mk"
.include "../../wip/libacars/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
