# $NetBSD$

DISTNAME=	mutmut-3.10.0
PKGNAME=	${PYPKGPREFIX}-${DISTNAME}
CATEGORIES=	devel python
MASTER_SITES=	${MASTER_SITE_PYPI:=m/mutmut/}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/boxed/mutmut
COMMENT=	Mutation testing for Python 3
LICENSE=	modified-bsd

TOOL_DEPENDS+=	${PYPKGPREFIX}-uv-build>=0:../../devel/py-uv-build
DEPENDS+=	${PYPKGPREFIX}-click>=8.4.2:../../devel/py-click
DEPENDS+=	${PYPKGPREFIX}-coverage>=7.3.0:../../devel/py-coverage
DEPENDS+=	${PYPKGPREFIX}-libcst>=1.9.0:../../lang/py-libcst
DEPENDS+=	${PYPKGPREFIX}-test>=6.2.5:../../devel/py-test
DEPENDS+=	${PYPKGPREFIX}-setproctitle>=1.3.7:../../sysutils/py-setproctitle
DEPENDS+=	${PYPKGPREFIX}-textual>=1.0.0:../../comms/py-textual

USE_LANGUAGES=	# none

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
