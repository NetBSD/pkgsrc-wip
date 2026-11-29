# $NetBSD$

DISTNAME=	icc-profiles-free_2.4
PKGNAME=	${DISTNAME:S/_/-/}
CATEGORIES=	graphics
MASTER_SITES=	http://deb.debian.org/debian/pool/main/i/icc-profiles-free/
EXTRACT_SUFX=	.tar.xz

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://salsa.debian.org/debian/icc-profiles-free
COMMENT=	ICC and ICM color profiles
#LICENSE=	zlib AND icc AND cc-by-sa-3.0 AND cc0-1.0 AND ICC~Behrmann AND ICC~Hewlett-Packard AND gnu-gpl-v3

WRKSRC=		${WRKDIR}/${PKGNAME_NOREV}
USE_LANGUAGES=	# none

INSTALLATION_DIRS+=	share/color/icc
INSTALLATION_DIRS+=	share/doc/icc-profiles-free
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/basICColor/printing
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/Compact-ICC
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/color.org
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/color.support
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/printing
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/openicc/base
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/openicc/printing
INSTALLATION_DIRS+=	share/doc/icc-profiles-free/photogamut.org

do-build:

do-install:
	cd ${WRKSRC} && ${INSTALL_DATA} */*.icc */*/*.icc */*/*/*.ICC */*/*/*.ICM */*/*/*.ti3 ${DESTDIR}${PREFIX}/share/color/icc
	${INSTALL_DATA} ${WRKSRC}/Compact-ICC-Profiles/readme.md ${DESTDIR}${PREFIX}/share/doc/icc-profiles-free/Compact-ICC
	${INSTALL_DATA} ${WRKSRC}/color.org/*.txt ${DESTDIR}${PREFIX}/share/doc/icc-profiles-free/color.org
	${INSTALL_DATA} ${WRKSRC}/color.support/*.txt ${DESTDIR}${PREFIX}/share/doc/icc-profiles-free/color.support
	${INSTALL_DATA} ${WRKSRC}/icc-profiles-basiccolor-printing2009/default_profiles/printing/*.pdf ${DESTDIR}${PREFIX}/share/doc/icc-profiles-free/basICColor/printing
	${INSTALL_DATA} ${WRKSRC}/icc-profiles-openicc/default_profiles/printing/README ${DESTDIR}${PREFIX}/share/doc/icc-profiles-free/openicc/printing
	${INSTALL_DATA} ${WRKSRC}/icc-profiles-openicc/default_profiles/base/README ${DESTDIR}${PREFIX}/share/doc/icc-profiles-free/openicc/base
	${INSTALL_DATA} ${WRKSRC}/photogamut.org/PhotoGamutRGB.txt ${DESTDIR}${PREFIX}/share/doc/icc-profiles-free/photogamut.org

.include "../../mk/bsd.pkg.mk"
