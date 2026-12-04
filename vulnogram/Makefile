# $NetBSD$

DISTNAME=	vulnogram-1.0.5
CATEGORIES=	security
MASTER_SITES=	${MASTER_SITE_LOCAL}

MAINTAINER=	leot@NetBSD.org
HOMEPAGE=	https://github.com/Vulnogram/Vulnogram/
COMMENT=	Tool for reserving, managing, and publishing CVEs
#LICENSE=	vulnogram-license

USE_TOOLS+=	pax

USE_LANGUAGES=	# none

INSTALLATION_DIRS=	share/vulnogram

#
# To create the distfile:
#
#   git clone https://github.com/Vulnogram/Vulnogram
#   git clone https://github.com/Vulnogram/Vulnogram.github.io
#   mkdir vulnogram-1.0.5
#   cd Vulnogram
#   cp -r LICENSE.md ../vulnogram-1.0.5
#   cd ../Vulnogram.github.io
#   cp -r css cvss4.html index.html js static ../vulnogram-1.0.5
#   cd ..
#   tar czf vulnogram-1.0.5.tar.gz vulnogram-1.0.5
#
# To upload it:
#
#   scp vulnogram-*.tar.gz ftp.NetBSD.org:/pub/pkgsrc/distfiles/LOCAL_PORTS/
#

do-build:

do-install:
	cd ${WRKSRC} && \
	  ${PAX} -rw . ${DESTDIR}${PREFIX}/share/vulnogram/.

.include "../../mk/bsd.pkg.mk"
