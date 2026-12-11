# $NetBSD$

DISTNAME=	v3.0.0-alpha.1
PKGNAME=	${GITHUB_PROJECT}-${DISTNAME:S,^v,,}
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=owainlewis/}
GITHUB_PROJECT=	neo
GITHUB_TAG=	refs/tags/v3.0.0-alpha.1
DIST_SUBDIR=	${GITHUB_PROJECT}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/owainlewis/neo/
COMMENT=	AI-powered coding agent for the terminal
LICENSE=	mit

WRKSRC=		${WRKDIR}/neo-3.0.0-alpha.1
USE_LANGUAGES=	c

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../mk/bsd.pkg.mk"
