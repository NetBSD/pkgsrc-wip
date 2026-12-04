# $NetBSD$

DISTNAME=	cvelib-1.8.0
PKGNAME=	${PYPKGPREFIX}-${DISTNAME}
CATEGORIES=	security python
MASTER_SITES=	${MASTER_SITE_PYPI:=c/cvelib/}

MAINTAINER=	leot@NetBSD.org
HOMEPAGE=	https://github.com/RedHatProductSecurity/cvelib
COMMENT=	Library and command line interface for the CVE Project services
LICENSE=	mit

TOOL_DEPENDS+=	${PYPKGPREFIX}-hatchling-[0-9]*:../../devel/py-hatchling
DEPENDS+=	${PYPKGPREFIX}-click>=7.1.2:../../devel/py-click
DEPENDS+=	${PYPKGPREFIX}-requests>=2.32.0:../../devel/py-requests
DEPENDS+=	${PYPKGPREFIX}-jsonschema>=4.7.2:../../textproc/py-jsonschema
TEST_DEPENDS+=	${PYPKGPREFIX}-test-[0-9]*:../../devel/py-test

USE_LANGUAGES=	# none

post-install:
	${MV} ${DESTDIR}${PREFIX}/bin/cve ${DESTDIR}${PREFIX}/bin/cve${PYVERSSUFFIX}

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
