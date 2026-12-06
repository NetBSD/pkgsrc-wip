# $NetBSD$

DISTNAME=	libacars-2.2.3
CATEGORIES=	ham
MASTER_SITES=	${MASTER_SITE_GITHUB:=szpajder/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/szpajder/libacars/
COMMENT=	Library for decoding various ACARS message payloads
LICENSE=	mit

USE_CC_FEATURES=	c11
USE_TOOLS+=		pkg-config

PKGCONFIG_OVERRIDE+=	libacars/libacars.pc.in

# Needed for memmem(3)
CFLAGS.NetBSD+=	-D_NETBSD_SOURCE

CMAKE_CONFIGURE_ARGS+=	-DJANSSON=TRUE
CMAKE_CONFIGURE_ARGS+=	-DLIBXML2=TRUE
CMAKE_CONFIGURE_ARGS+=	-DZLIB=TRUE

.include "../../devel/cmake/build.mk"
.include "../../devel/zlib/buildlink3.mk"
.include "../../textproc/jansson/buildlink3.mk"
.include "../../textproc/libxml2/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
