# $NetBSD$

DISTNAME=	dmarc-cat-0.15.0
CATEGORIES=	mail
MASTER_SITES=	${MASTER_SITE_GITHUB:=keltia/}
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}
EXTRACT_SUFX=	.zip

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/keltia/dmarc-cat/
COMMENT=	Analyze and display the content of DMARC XML Reports
LICENSE=	2-clause-bsd

WRKSRC=	${WRKDIR}/${DISTNAME}

MAKE_ENV+=	CGO_LDFLAGS="-L${BUILDLINK_PREFIX.gpgme}/lib ${COMPILER_RPATH_FLAG}${BUILDLINK_PREFIX.gpgme}/lib"

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
.include "../../security/gpgme/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
