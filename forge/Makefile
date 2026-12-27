# $NetBSD$

DISTNAME=	forge-0.12.0
CATEGORIES=	devel net
MASTER_SITES=	${MASTER_SITE_GITHUB:=git-pkgs/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/git-pkgs/forge/
COMMENT=	Library and tools for working with forges
LICENSE=	mit

USE_LANGUAGES=	c

post-install:
	${RM} ${DESTDIR}${PREFIX}/bin/generate-man

.include "go-modules.mk"
.include "../../lang/go/go-module.mk"
.include "../../mk/bsd.pkg.mk"
