# $NetBSD$

DISTNAME=	tree-sitter-python-0.25.0
PKGNAME=	${PYPKGPREFIX}-${DISTNAME}
CATEGORIES=	textproc python
MASTER_SITES=	${MASTER_SITE_GITHUB:=tree-sitter/}
GITHUB_PROJECT=	tree-sitter-python
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/tree-sitter/tree-sitter-python
COMMENT=	Python grammar for py-tree-sitter
LICENSE=	mit

TOOL_DEPENDS+=	${PYPKGPREFIX}-setuptools>=78:../../devel/py-setuptools

WRKSRC=		${WRKDIR}/${DISTNAME}

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
