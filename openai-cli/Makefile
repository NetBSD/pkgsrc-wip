# $NetBSD$

DISTNAME=	openai-cli-1.66.1
CATEGORIES=	math
MASTER_SITES=	${MASTER_SITE_GITHUB:=openai/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	bartosz.kuzma@gmail.com
HOMEPAGE=	https://github.com/openai/openai-cli/
COMMENT=	The official command-line tool for the OpenAI REST API
LICENSE=	apache-2.0

.include "go-modules.mk"

USE_LANGUAGES=	c

.include "../../lang/go/go-module.mk"
.include "../../mk/bsd.pkg.mk"
