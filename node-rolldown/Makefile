# $NetBSD$

DISTNAME=	rolldown-1.2.8
PKGNAME=	node-${DISTNAME}
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=rolldown/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	kikadf@NetBSD.org
HOMEPAGE=	https://rolldown.rs/
COMMENT=	Native Node-API binding of the Rolldown JavaScript bundler
LICENSE=	mit

# mimalloc is built with cmake
TOOL_DEPENDS+=	cmake-[0-9]*:../../devel/cmake
USE_TOOLS+=	gmake
USE_LANGUAGES=	c c++

NODE_ARCH=	${MACHINE_ARCH:S/aarch64/arm64/:S/x86_64/x64/}
PLIST_SUBST+=	NODE_ARCH=${NODE_ARCH}
WRKSRC=		${WRKDIR}/${DISTNAME}

INSTALLATION_DIRS+=	lib/rolldown

do-install:
	${INSTALL_LIB} ${WRKSRC}/target/release/librolldown_binding.so \
		${DESTDIR}${PREFIX}/lib/rolldown/rolldown-binding.${LOWER_OPSYS}-${NODE_ARCH}.node

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
CARGO_ARGS+=	-p rolldown_binding --lib
.include "../../mk/bsd.pkg.mk"
