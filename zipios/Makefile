# $NetBSD: Makefile,v 1.2 2012/10/07 20:11:11 asau Exp $
#

DISTNAME=	Zipios-2.3.4
PKGNAME=	${DISTNAME:Q:S/Z/z/}
CATEGORIES=	archivers
MASTER_SITES=	${MASTER_SITE_GITHUB:=Zipios/}
GITHUB_TAG=	refs/tags/${PKGVERSION_NOREV}

MAINTAINER=	ryoon@NetBSD.org
HOMEPAGE=	https://zipios.sourceforge.io/
COMMENT=	java.util.zip-like C++ library for reading and writing Zip files
LICENSE=	gnu-lgpl-v2.1

WRKSRC=		${WRKDIR}/${DISTNAME}

USE_LANGUAGES=	c c++
USE_LIBTOOL=	yes

.include "../../devel/cmake/build.mk"
.include "../../mk/bsd.pkg.mk"
