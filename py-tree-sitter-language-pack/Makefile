# $NetBSD$

VERSION=	2.4.0
DISTNAME=	tree_sitter_language_pack-${VERSION}
PKGNAME=	${PYPKGPREFIX}-${DISTNAME:S/_/-/g}
CATEGORIES=	textproc devel python
MASTER_SITES=	${MASTER_SITE_PYPI:=t/tree_sitter_language_pack/}
DISTFILES=	${DEFAULT_DISTFILES} parser-sources-${VERSION}.tar.zst parser-sources-${VERSION}.tar.zst.sha256
MASTER_SITES+=	https://github.com/xberg-io/tree-sitter-language-pack/releases/download/v${VERSION}/

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/xberg-io/tree-sitter-language-pack
COMMENT=	Pre-compiled tree-sitter grammars for 587 programming languages
LICENSE=	mit

TOOL_DEPENDS+=	${PYPKGPREFIX}-maturin>=0:../../devel/py-maturin

# use pkgsrc distfile
MAKE_ENV+=	TSLP_SOURCE_BUNDLE_URL=file://${WRKDIR}/parser-sources-${VERSION}.tar.zst
# compile in all grammars - otherwise it tries to download them when it needs them
# but the binaries are only provided for (some) Linux/macOS/Windows
MAKE_ENV+=	TSLP_LANGUAGES=all
MAKE_ENV+=	TSLP_LINK_MODE=static

USE_LANGUAGES=	c c++

post-extract:
	${CP} ${_DISTDIR}/parser-sources-${VERSION}.tar.zst* ${WRKDIR}

.include "cargo-depends.mk"

.include "../../lang/python/wheel.mk"
.include "../../lang/rust/cargo.mk"
.include "../../mk/bsd.pkg.mk"
