# $NetBSD$

.include "../../wip/tree-sitter-fortran/Makefile.common"

PKGNAME=	${PYPKGPREFIX}-${DISTNAME}

CATEGORIES=	textproc python
COMMENT=	Fortran grammar for py-tree-sitter

TOOL_DEPENDS+=	${PYPKGPREFIX}-setuptools>=78:../../devel/py-setuptools

WRKSRC=		${WRKDIR}/${DISTNAME}

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
