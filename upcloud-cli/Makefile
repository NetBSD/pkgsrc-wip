# $NetBSD$

DISTNAME=	upcloud-cli-3.37.0
CATEGORIES=	net
MASTER_SITES=	${MASTER_SITE_GITHUB:=UpCloudLtd/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/UpCloudLtd/upcloud-cli
COMMENT=	UpCloud command line client (upctl)
LICENSE=	mit

GOFLAGS+=		-tags release -ldflags ' \
			-X github.com/UpCloudLtd/upcloud-cli/v3/internal/config.Version=${GITHUB_TAG}'
GO_BUILD_PATTERN+=	./cmd/upctl

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
.include "../../mk/bsd.pkg.mk"
