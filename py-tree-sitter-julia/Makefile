# $NetBSD$

.include "../../wip/tree-sitter-julia/Makefile.common"

PKGNAME=	${PYPKGPREFIX}-${DISTNAME}

CATEGORIES=	textproc python
COMMENT=	Julia grammar for py-tree-sitter

TOOL_DEPENDS+=	${PYPKGPREFIX}-setuptools>=78:../../devel/py-setuptools

WRKSRC=		${WRKDIR}/${DISTNAME}

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
