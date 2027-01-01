# $NetBSD$

DISTNAME=	cryptogrep-1.3.0
CATEGORIES=	security python
MASTER_SITES=	${MASTER_SITE_GITHUB:=trailofbits/}
GITHUB_TAG=	${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/trailofbits/cryptogrep/
COMMENT=	Find and audit use of cryptographic APIs in your code base
LICENSE=	mit

TOOL_DEPENDS+=	${PYPKGPREFIX}-hatchling>=0:../../devel/py-hatchling
DEPENDS+=	${PYPKGPREFIX}-click>=8.1:../../devel/py-click
DEPENDS+=	${PYPKGPREFIX}-click-help-colors>=0.9.4:../../wip/py-click-help-colors
DEPENDS+=	${PYPKGPREFIX}-jsonschema>=4.23:../../textproc/py-jsonschema
DEPENDS+=	${PYPKGPREFIX}-loguru>=0:../../sysutils/py-loguru
DEPENDS+=	${PYPKGPREFIX}-tree-sitter>=0.25:../../textproc/py-tree-sitter
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-language-pack>=1.0:../../wip/py-tree-sitter-language-pack

USE_LANGUAGES=	c c++
# for testing
USE_TOOLS+=	git

WRKSRC=		${WRKDIR}/${DISTNAME}

TEST_ENV+=	PYTHONPATH=${WRKSRC}/src

.if make(test)
ALLOW_NETWORK_ACCESS=	yes
.endif

# as of 1.3.0
# 14 failed, 4714 passed

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
