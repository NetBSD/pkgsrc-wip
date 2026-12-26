# $NetBSD: Makefile,v 1.2 2026/12/09 08:36:29 bsiegert Exp $

DISTNAME=	terraform-provider-porkbun-0.5.0
CATEGORIES=	net
MASTER_SITES=	${MASTER_SITE_GITHUB:=jianyuan/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://registry.terraform.io/providers/jianyuan/porkbun
COMMENT=	Terraform provider for Porkbun
LICENSE=	mit

#GO_BUILD_PATTERN=	.

TERRAFORM_PROVIDER_BIN=		terraform-provider-porkbun
TERRAFORM_PROVIDER_NAMESPACE=	jianyuan
TERRAFORM_PROVIDER_TYPE=	porkbun

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
.include "../../net/terraform/provider.mk"
.include "../../mk/bsd.pkg.mk"
