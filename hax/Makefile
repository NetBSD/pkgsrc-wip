# $NetBSD$

DISTNAME=	hax-0.7.0
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=OleksandrChekhovskyi/}
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}

MAINTAINER=	bartosz.kuzma@gmail.com
HOMEPAGE=	https://github.com/OleksandrChekhovskyi/hax/
COMMENT=	Minimalist terminal-native coding agent written in C
LICENSE=	mit

USE_TOOLS+=	pkg-config

WRKSRC=		${WRKDIR}/${DISTNAME}

.include "../../devel/meson/build.mk"
.include "../../textproc/jansson/buildlink3.mk"
.include "../../www/curl/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
