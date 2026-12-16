# $NetBSD$

DISTNAME=	sounddevice-0.5.6
PKGNAME=	${PYPKGPREFIX}-${DISTNAME}
CATEGORIES=	audio python
MASTER_SITES=	${MASTER_SITE_PYPI:=s/sounddevice/}

MAINTAINER=	bartosz.kuzma@gmail.com
HOMEPAGE=	https://pypi.org/project/sounddevice/
COMMENT=	Play and Record Sound with Python
LICENSE=	mit

DEPENDS+=	${PYPKGPREFIX}-cffi-[0-9]*:../../devel/py-cffi

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
