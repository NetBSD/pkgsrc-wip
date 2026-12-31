# $NetBSD$

DISTNAME=	1.6
PKGNAME=	toile-${DISTNAME}
CATEGORIES=	www
MASTER_SITES=	https://hg.slitaz.org/toile/archive/
DIST_SUBDIR=	toile

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://hg.slitaz.org/toile/
COMMENT=	Lightweight GTK 3 web browser on the Soie engine
LICENSE=	gnu-gpl-v3

USE_CC_FEATURES=	c99

WRKSRC=			${WRKDIR}/${PKGNAME_NOREV}
USE_PKGLOCALEDIR=	yes
USE_TOOLS+=		gmake pkg-config

MAKE_FLAGS+=		PREFIX=${PREFIX}

.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../wip/soie/buildlink3.mk"
.include "../../www/webkit-gtk41/buildlink3.mk"
.include "../../x11/gtk3/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
