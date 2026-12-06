# $NetBSD$

DISTNAME=	weavon-0.2.0
CATEGORIES=	converters
MASTER_SITES=	${MASTER_SITE_GITHUB:=weavon/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/weavon/weavon/
COMMENT=	Fast Rust drop-in replacement for Pandoc 3.13
LICENSE=	apache-2.0 AND mit

RUSTFLAGS+=	-C link-arg=${COMPILER_RPATH_FLAG}${BUILDLINK_PREFIX.lua}/lib

INSTALLATION_DIRS+=	bin

# The workspace root is a virtual manifest, so `cargo install --path .`
# would fail; install the already-built CLI binary directly.
do-install:
	${INSTALL_PROGRAM} ${CARGO_WRKSRC}/target/release/weavon ${DESTDIR}${PREFIX}/bin/weavon

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../lang/lua/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
