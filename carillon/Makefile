# $NetBSD$

DISTNAME=	carillon-1.0.0
CATEGORIES=	misc
MASTER_SITES=	${MASTER_SITE_GITHUB:=pimalaya/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/pimalaya/carillon/
COMMENT=	CLI to watch PIM collection changes
LICENSE=	apache-2.0 OR mit

# See, https://github.com/briansmith/ring/issues/1999
.include "../../mk/compiler/i386-sse2.mk"

USE_LANGUAGES=	c c++

.include "cargo-depends.mk"

USE_TOOLS+=	cmake pkg-config perl gmake

RUST_REQ=	1.89

INSTALLATION_DIRS=	bin
INSTALLATION_DIRS+=	share/bash-completion/completions
INSTALLATION_DIRS+=	share/fish/vendor_completions.d
INSTALLATION_DIRS+=	share/zsh/site-functions

MAKE_ENV+=	OPENSSL_DIR=${BUILDLINK_PREFIX.openssl}
RUSTFLAGS+=	-C link-arg=${COMPILER_RPATH_FLAG}${BUILDLINK_PREFIX.dbus}/lib

BIN_CMD=	${WRKSRC}/target/release/carillon

pre-install:
	cd ${WRKSRC} && ${BIN_CMD} completion bash > carillon.bash
	cd ${WRKSRC} && ${BIN_CMD} completion fish > carillon.fish
	cd ${WRKSRC} && ${BIN_CMD} completion zsh > carillon.zsh

do-install:
	${INSTALL_PROGRAM} ${BIN_CMD} ${DESTDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/carillon.bash ${DESTDIR}${PREFIX}/share/bash-completion/completions/carillon
	${INSTALL_DATA} ${WRKSRC}/carillon.fish ${DESTDIR}${PREFIX}/share/fish/vendor_completions.d/carillon.fish
	${INSTALL_DATA} ${WRKSRC}/carillon.zsh ${DESTDIR}${PREFIX}/share/zsh/site-functions/_carillon

# Do not enable the vendored libdbus, it only supports Linux.
# Use the system libdbus via pkg-config instead.
CARGO_NO_DEFAULT_FEATURES=	YES
CARGO_FEATURES+=		rustls-ring imap jmap maildir caldav carddav \
				msgraph gmail gcal gpeople pimdir notify

.include "../../lang/rust/cargo.mk"
.include "../../security/openssl/buildlink3.mk"
.include "../../sysutils/dbus/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
