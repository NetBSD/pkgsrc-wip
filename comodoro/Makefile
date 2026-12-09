# $NetBSD$

DISTNAME=	comodoro-3.0.0
CATEGORIES=	misc
MASTER_SITES=	${MASTER_SITE_GITHUB:=pimalaya/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/pimalaya/comodoro/
COMMENT=	CLI to manage timers
LICENSE=	apache-2.0 OR mit

# See, https://github.com/briansmith/ring/issues/1999
.include "../../mk/compiler/i386-sse2.mk"

USE_LANGUAGES=	c c++

.include "cargo-depends.mk"

USE_TOOLS+=	pkg-config

RUST_REQ=	1.89

INSTALLATION_DIRS=	bin
INSTALLATION_DIRS+=	${PKGMANDIR}/man1
INSTALLATION_DIRS+=	share/bash-completion/completions
INSTALLATION_DIRS+=	share/fish/vendor_completions.d
INSTALLATION_DIRS+=	share/zsh/site-functions

MAKE_ENV+=		OPENSSL_DIR=${BUILDLINK_PREFIX.openssl}
RUSTFLAGS+=		-C link-arg=${COMPILER_RPATH_FLAG}${BUILDLINK_PREFIX.dbus}/lib

BIN_CMD=		${WRKSRC}/target/release/comodoro

pre-install:
	${MKDIR} ${WRKSRC}/man1
	cd ${WRKSRC} && ${BIN_CMD} manuals --dir ${WRKSRC}/man1
	cd ${WRKSRC} && ${BIN_CMD} completion bash > comodoro.bash
	cd ${WRKSRC} && ${BIN_CMD} completion fish > comodoro.fish
	cd ${WRKSRC} && ${BIN_CMD} completion zsh > comodoro.zsh

do-install:
	${INSTALL_PROGRAM} ${BIN_CMD} ${DESTDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/man1/*.1 ${DESTDIR}${PREFIX}/${PKGMANDIR}/man1
	${INSTALL_DATA} ${WRKSRC}/comodoro.bash ${DESTDIR}${PREFIX}/share/bash-completion/completions/comodoro
	${INSTALL_DATA} ${WRKSRC}/comodoro.fish ${DESTDIR}${PREFIX}/share/fish/vendor_completions.d/comodoro.fish
	${INSTALL_DATA} ${WRKSRC}/comodoro.zsh ${DESTDIR}${PREFIX}/share/zsh/site-functions/_comodoro

# Do not enable the vendored libdbus, it only supports Linux.
# Use the system libdbus via pkg-config instead.
CARGO_NO_DEFAULT_FEATURES=	YES
CARGO_FEATURES+=		notify

.include "../../lang/rust/cargo.mk"
.include "../../security/openssl/buildlink3.mk"
.include "../../sysutils/dbus/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
