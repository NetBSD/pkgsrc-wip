# $NetBSD$

DISTNAME=	markdown-reader-v0.1.35
PKGNAME=	${DISTNAME:S,-v,-,}
CATEGORIES=	textproc
MASTER_SITES=	${MASTER_SITE_GITHUB:=joshka/}
GITHUB_PROJECT=	tui-markdown
GITHUB_TAG=	refs/tags/markdown-reader-v0.1.35
DIST_SUBDIR=	${GITHUB_PROJECT}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/joshka/tui-markdown/
COMMENT=	Ratatui library and TUI app for rendering Markdown


LICENSE=		mit OR apache-2.0
CARGO_INSTALL_PATH=	markdown-reader

WRKSRC=			${WRKDIR}/tui-markdown-markdown-reader-v0.1.35
USE_LANGUAGES=		c

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../mk/bsd.pkg.mk"
