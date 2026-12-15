# $NetBSD$

DISTNAME=	nhrpd-1.0
CATEGORIES=	net
MASTER_SITES=	${MASTER_SITE_GITHUB:=altus1970/}
GITHUB_PROJECT=	nhrpd
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER= 	altus1970@gmail.com	
HOMEPAGE=	https://github.com
COMMENT=	Lightweight NHRP/mGRE DMVPN daemon for BSD
LICENSE=	2-clause-bsd

USE_LANGUAGES=	c

RCD_SCRIPTS=	nhrpd

INSTALLATION_DIRS=	sbin ${PKGMANDIR}/man8 share/doc/nhrpd

do-build:
	cd ${WRKSRC} && ${CC} ${CFLAGS} ${LDFLAGS} -O2 -Wall -Wextra -o nhrpd nhrpd.c

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/nhrpd ${DESTDIR}${PREFIX}/sbin/nhrpd
	${INSTALL_MAN} ${WRKSRC}/nhrpd.8 ${DESTDIR}${PREFIX}/${PKGMANDIR}/man8/nhrpd.8
	${INSTALL_DATA} ${WRKSRC}/LICENSE ${DESTDIR}${PREFIX}/share/doc/nhrpd/LICENSE

.include "../../mk/bsd.pkg.mk"

