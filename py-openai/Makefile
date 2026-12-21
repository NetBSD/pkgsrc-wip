# $NetBSD$

DISTNAME=	openai-3.74.1
PKGNAME=	${PYPKGPREFIX}-${DISTNAME}
CATEGORIES=	math python
MASTER_SITES=	${MASTER_SITE_PYPI:=o/openai/}

MAINTAINER=	minskim@NetBSD.org
HOMEPAGE=	https://pypi.org/project/openai/
COMMENT=	OpenAI Python Library
LICENSE=	mit

TOOL_DEPENDS+=	${PYPKGPREFIX}-wheel-[0-9]*:../../devel/py-wheel

DEPENDS+=	${PYPKGPREFIX}-httpx2-[0-9]*:../../www/py-httpx2
DEPENDS+=	${PYPKGPREFIX}-pydantic-[0-9]*:../../devel/py-pydantic
DEPENDS+=	${PYPKGPREFIX}-typing-extensions-[0-9]*:../../devel/py-typing-extensions
DEPENDS+=	${PYPKGPREFIX}-anyio-[0-9]*:../../devel/py-anyio
DEPENDS+=	${PYPKGPREFIX}-sniffio-[0-9]*:../../misc/py-sniffio
DEPENDS+=	${PYPKGPREFIX}-jiter-[0-9]*:../../wip/py-jiter

DEPENDS+=	${PYPKGPREFIX}-aiohttp-[0-9]*:../../www/py-aiohttp
DEPENDS+=	${PYPKGPREFIX}-multidict-[0-9]*:../../databases/py-multidict
DEPENDS+=	${PYPKGPREFIX}-yarl-[0-9]*:../../www/py-yarl

DEPEND+=	${PYPKGPREFIX}-websockets-[0-9]*:../../www/py-websockets

DEPENDS+=	${PYPKGPREFIX}-numpy-[0-9]*:../../math/py-numpy
DEPENDS+=	${PYPKGPREFIX}-pandas>=1.2.3:../../math/py-pandas

DEPENDS+=	${PYPKGPREFIX}-sounddevice-[0-9]*:../../wip/py-sounddevice

DEPENDS+=	${PYPKGPREFIX}-botocore-[0-9]*:../../net/py-botocore
DEPENDS+=	${PYPKGPREFIX}-urllib3-[0-9]*:../../www/py-urllib3

USE_LANGUAGES=	# none

PYTHON_VERSIONS_INCOMPATIBLE=	27

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
