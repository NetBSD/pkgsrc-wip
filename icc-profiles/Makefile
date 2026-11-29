# $NetBSD$

DISTNAME=	icc-profiles_2.6
PKGNAME=	${DISTNAME:S/_/-/}
CATEGORIES=	graphics
# TODO: find better (Debian) site
MASTER_SITES=	https://mirror.lagoon.nc/kali/pool/non-free/i/icc-profiles/
EXTRACT_SUFX=	.tar.xz

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://salsa.debian.org/debian/icc-profiles
COMMENT=	ICC and ICM color profiles
#LICENSE=	Debian (upstream) just said 'unknown' for most

WRKSRC=		${WRKDIR}/${PKGNAME_NOREV}
USE_LANGUAGES=	# none

INSTALLATION_DIRS+=	share/color/icc

do-build:

do-install:
	cd ${WRKSRC} && ${INSTALL_DATA} */*.icc */*.icm ${DESTDIR}${PREFIX}/share/color/icc

.include "../../mk/bsd.pkg.mk"
