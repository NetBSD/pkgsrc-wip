# $NetBSD$

PKGNAME=	suse_dotnet-${SUSE_VERSION}
CATEGORIES=	emulators
RPMPKGS+=	libicu69-69.1-7.3.2.${SUSE_ARCH}
RPMPKGS+=	libicu69-ledata-69.1-7.3.2.noarch

MAINTAINER=	pkgsrc-users@NetBSD.org
COMMENT=	Linux compatibility package for .NET

EMUL_MODULES.linux=	base openssl

.include "../../emulators/suse15_linux/Makefile.common"
.include "../../mk/bsd.pkg.mk"
