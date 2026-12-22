# $NetBSD$

DISTNAME=	ortie-3.1.0
CATEGORIES=	security
MASTER_SITES=	${MASTER_SITE_GITHUB:=pimalaya/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/pimalaya/ortie/
COMMENT=	CLI to manage OAuth tokens
LICENSE=	apache-2.0 OR mit


# See, https://github.com/briansmith/ring/issues/1999
.include "../../mk/compiler/i386-sse2.mk"

USE_LANGUAGES=	c c++

.include "cargo-depends.mk"

USE_TOOLS+=	cmake pkg-config perl gmake

RUST_REQ=	1.89

INSTALLATION_DIRS=	bin

MAKE_ENV+=	OPENSSL_DIR=${BUILDLINK_PREFIX.openssl}

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/target/release/ortie ${DESTDIR}${PREFIX}/bin

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../security/openssl/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
