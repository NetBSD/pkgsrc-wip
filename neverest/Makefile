# $NetBSD$

DISTNAME=	neverest-1.0.0
CATEGORIES=	misc
MASTER_SITES=	${MASTER_SITE_GITHUB:=pimalaya/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/pimalaya/neverest/
COMMENT=	CLI to synchronize mails, contacts and calendars
LICENSE=	apache-2.0 OR mit

# See, https://github.com/briansmith/ring/issues/1999
.include "../../mk/compiler/i386-sse2.mk"

USE_LANGUAGES=	c c++
USE_TOOLS+=	cmake pkg-config

RUST_REQ=	1.89

INSTALLATION_DIRS=	bin
INSTALLATION_DIRS+=	share/bash-completion/completions
INSTALLATION_DIRS+=	share/fish/vendor_completions.d
INSTALLATION_DIRS+=	share/zsh/site-functions
INSTALLATION_DIRS+=	share/examples/neverest

MAKE_ENV+=	OPENSSL_DIR=${BUILDLINK_PREFIX.openssl}

BIN_CMD=	${WRKSRC}/target/release/neverest

pre-install:
	cd ${WRKSRC} && ${BIN_CMD} completion bash > neverest.bash
	cd ${WRKSRC} && ${BIN_CMD} completion fish > neverest.fish
	cd ${WRKSRC} && ${BIN_CMD} completion zsh > neverest.zsh

do-install:
	${INSTALL_PROGRAM} ${BIN_CMD} ${DESTDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/neverest.bash ${DESTDIR}${PREFIX}/share/bash-completion/completions/neverest
	${INSTALL_DATA} ${WRKSRC}/neverest.fish ${DESTDIR}${PREFIX}/share/fish/vendor_completions.d/neverest.fish
	${INSTALL_DATA} ${WRKSRC}/neverest.zsh ${DESTDIR}${PREFIX}/share/zsh/site-functions/_neverest
	${INSTALL_DATA} ${WRKSRC}/config.sample.toml ${DESTDIR}${PREFIX}/share/examples/neverest

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../security/openssl/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
