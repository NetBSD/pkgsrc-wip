# $NetBSD: Makefile,v 1.1 2026/11/30 14:14:41 leot Exp $

DISTNAME=	terraform-provider-upcloud-5.50.1
CATEGORIES=	net
MASTER_SITES=	${MASTER_SITE_GITHUB:=upcloudltd/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://registry.terraform.io/providers/UpCloudLtd/upcloud
COMMENT=	Terraform provider for UpCloud
LICENSE=	mit

GO_BUILD_PATTERN=	.

TERRAFORM_PROVIDER_BIN=		terraform-provider-upcloud
TERRAFORM_PROVIDER_NAMESPACE=	UpCloudLtd
TERRAFORM_PROVIDER_TYPE=	upcloud

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
.include "../../net/terraform/provider.mk"
.include "../../mk/bsd.pkg.mk"
