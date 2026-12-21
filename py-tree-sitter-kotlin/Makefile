# $NetBSD$

.include "../../wip/tree-sitter-kotlin/Makefile.common"

PKGNAME=	${PYPKGPREFIX}-${DISTNAME}

CATEGORIES=	textproc python
COMMENT=	Kotlin grammar for py-tree-sitter

TOOL_DEPENDS+=	${PYPKGPREFIX}-setuptools>=78:../../devel/py-setuptools

WRKSRC=		${WRKDIR}/${DISTNAME}

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
