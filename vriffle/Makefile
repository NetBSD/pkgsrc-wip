# $NetBSD$

DISTNAME=	vriffle-v16
PKGNAME=	${DISTNAME:S/-v/-/}
CATEGORIES=	textproc x11
MASTER_SITES=	https://canonical.org/~kragen/sw/vriffle/

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://canonical.org/~kragen/sw/vriffle/
COMMENT=	Fast GPU-based text renderer
LICENSE=	gnu-gpl-v3

DEPENDS+=	dejavu-ttf-[0-9]*:../../fonts/dejavu-ttf
DEPENDS+=	tex-hyphen-base-[0-9]*:../../print/tex-hyphen-base

WRKSRC=		${WRKDIR}/vriffle

USE_TOOLS+=	gmake pkg-config

INSTALLATION_DIRS+=	bin share/doc/vriffle

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/vriffle ${DESTDIR}${PREFIX}/bin
	${INSTALL_PROGRAM} ${WRKSRC}/README.md ${DESTDIR}${PREFIX}/share/doc/vriffle

.include "../../devel/zlib/buildlink3.mk"
.include "../../graphics/freetype2/buildlink3.mk"
.include "../../x11/libX11/buildlink3.mk"
.include "../../x11/libXext/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
