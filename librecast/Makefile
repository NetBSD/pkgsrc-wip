# $NetBSD$
VERSION=		0.12.0
DISTNAME=		librecast-${VERSION}
CATEGORIES=		devel
MASTER_SITES=		${MASTER_SITE_CODEBERG:=librecast/}
CODEBERG_PROJECT=	librecast
CODEBERG_TAG=		v${VERSION}
DISTFILES=		${DISTNAME}.tar.gz

MAINTAINER=	drixter@e-utp.net
HOMEPAGE=	https://codeberg.org/librecast/librecast
COMMENT=	C multicast library which aims to make working with multicast easier
LICENSE=	gnu-gpl-v2 AND gnu-gpl-v3

USE_LANGUAGES=		c c++
USE_TOOLS+=		gmake autoreconf autoconf automake aclocal
GNU_CONFIGURE=		yes

pre-configure:
	cd ${WRKSRC} && autoreconf --install

WRKSRC=		${WRKDIR}/librecast

INSTALLATION_DIRS+=	lib
INSTALLATION_DIRS+=	include
INSTALLATION_DIRS+=	include/librecast
INSTALLATION_DIRS+=	${PKGMANDIR}/man3
INSTALLATION_DIRS+=	${PKGMANDIR}/man7

do-install:
	${INSTALL_LIB} ${WRKSRC}/src/liblibrecast.so \
	${DESTDIR}${PREFIX}/lib/liblibrecast.so.0.7
	${LN} -sf liblibrecast.so.0.7 \
		${DESTDIR}${PREFIX}/lib/liblibrecast.so
	${INSTALL_DATA} ${WRKSRC}/include/librecast.h \
		${DESTDIR}${PREFIX}/include
	${INSTALL_DATA} ${WRKSRC}/include/librecast/*.h \
		${DESTDIR}${PREFIX}/include/librecast
	${INSTALL_MAN} ${WRKSRC}/doc/*.3 \
		${DESTDIR}${PREFIX}/${PKGMANDIR}/man3
	${INSTALL_MAN} ${WRKSRC}/doc/*.7 \
		${DESTDIR}${PREFIX}/${PKGMANDIR}/man7

.include "../devel/lcrq/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
