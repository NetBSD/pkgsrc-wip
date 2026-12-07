# $NetBSD$

DISTNAME=	weavon-0.3.0
CATEGORIES=	converters
MASTER_SITES=	${MASTER_SITE_GITHUB:=weavon/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/weavon/weavon/
COMMENT=	Fast Rust drop-in replacement for Pandoc 3.13
LICENSE=	apache-2.0 AND mit

RUST_REQ=	1.88.0
RUSTFLAGS+=	-C link-arg=${COMPILER_RPATH_FLAG}${BUILDLINK_PREFIX.lua}/lib

INSTALLATION_DIRS+=	bin

CARGO_INSTALL_ARGS=	install --path crates/weavon-cli --root ${DESTDIR}${PREFIX} ${DEFAULT_CARGO_ARGS}

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../lang/lua/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
