# $NetBSD$
VERSION=		0.5.0
DISTNAME=		lcrq-${VERSION}
CATEGORIES=		devel
MASTER_SITES=		${MASTER_SITE_CODEBERG:=librecast/}
CODEBERG_PROJECT=	lcrq
CODEBERG_TAG=		v${VERSION}
DISTFILES=		${DISTNAME}.tar.gz

MAINTAINER=	drixter@e-utp.net
HOMEPAGE=	https://codeberg.org/librecast/lcrq
COMMENT=	RaptorQ, RLNC and BATS network coding library for Librecast
LICENSE=	gnu-gpl-v2 AND gnu-gpl-v3

USE_LANGUAGES=		c
USE_TOOLS+=		gmake autoreconf autoconf automake aclocal
GNU_CONFIGURE=		yes

pre-configure:
	cd ${WRKSRC} && autoreconf --install

INSTALLATION_DIRS+=	lib
INSTALLATION_DIRS+=	include
INSTALLATION_DIRS+=	${PKGMANDIR}/man1
INSTALLATION_DIRS+=	${PKGMANDIR}/man3
INSTALLATION_DIRS+=	${PKGMANDIR}/man7

do-install:
	${INSTALL_LIB} ${WRKSRC}/src/liblcrq.so.1.0 \
		${DESTDIR}${PREFIX}/lib/liblcrq.so.1.0
	${LN} -sf liblcrq.so.1.0 \
		${DESTDIR}${PREFIX}/lib/liblcrq.so.1
	${LN} -sf liblcrq.so.1.0 \
		${DESTDIR}${PREFIX}/lib/liblcrq.so

	${INSTALL_DATA} ${WRKSRC}/include/bats.h \
		${DESTDIR}${PREFIX}/include
	${INSTALL_DATA} ${WRKSRC}/include/lcrq.h \
		${DESTDIR}${PREFIX}/include
	${INSTALL_DATA} ${WRKSRC}/include/rlnc.h \
		${DESTDIR}${PREFIX}/include

	${INSTALL_MAN} ${WRKSRC}/doc/*.1 \
		${DESTDIR}${PREFIX}/${PKGMANDIR}/man1
	${INSTALL_MAN} ${WRKSRC}/doc/*.3 \
		${DESTDIR}${PREFIX}/${PKGMANDIR}/man3
	${INSTALL_MAN} ${WRKSRC}/doc/*.7 \
		${DESTDIR}${PREFIX}/${PKGMANDIR}/man7

WRKSRC=		${WRKDIR}/lcrq

.include "../../mk/bsd.pkg.mk"
