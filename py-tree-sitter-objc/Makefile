# $NetBSD$

.include "../../wip/tree-sitter-objc/Makefile.common"

PKGNAME=	${PYPKGPREFIX}-${DISTNAME}

CATEGORIES=	textproc python
COMMENT=	Objective C grammar for py-tree-sitter

TOOL_DEPENDS+=	${PYPKGPREFIX}-setuptools>=78:../../devel/py-setuptools

WRKSRC=		${WRKDIR}/${DISTNAME}

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
