# $NetBSD$

DISTNAME=	ovhcloud-cli-0.17.2
CATEGORIES=	net
MASTER_SITES=	${MASTER_SITE_GITHUB:=ovh/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/ovh/ovhcloud-cli
COMMENT=	Command Line Interface to manage your OVHcloud services
LICENSE=	apache-2.0

GOFLAGS+=		-ldflags ' \
			-X github.com/ovh/ovhcloud-cli/internal/version.Version=${GITHUB_TAG}'
GO_BUILD_PATTERN+=	./cmd/ovhcloud

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
.include "../../mk/bsd.pkg.mk"
