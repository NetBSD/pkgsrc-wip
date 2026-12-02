# $NetBSD$

DISTNAME=	calendula-1.0.0
CATEGORIES=	misc
MASTER_SITES=	${MASTER_SITE_GITHUB:=pimalaya/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/pimalaya/calendula/
COMMENT=	CLI to manage calendars
LICENSE=	apache-2.0 OR mit

# See, https://github.com/briansmith/ring/issues/1999
.include "../../mk/compiler/i386-sse2.mk"

USE_LANGUAGES=	c c++

.include "cargo-depends.mk"

USE_TOOLS+=	cmake

RUST_REQ=	1.89

INSTALLATION_DIRS=	bin
INSTALLATION_DIRS+=	${PKGMANDIR}/man1
INSTALLATION_DIRS+=	share/bash-completion/completions
INSTALLATION_DIRS+=	share/fish/vendor_completions.d
INSTALLATION_DIRS+=	share/zsh/site-functions

MAKE_ENV+=		OPENSSL_DIR=${BUILDLINK_PREFIX.openssl}

BIN_CMD=		${WRKSRC}/target/release/calendula

pre-install:
	cd ${WRKSRC} && ${BIN_CMD} manuals --dir ${DESTDIR}${PREFIX}/${PKGMANDIR}/man1
	cd ${WRKSRC} && ${BIN_CMD} completion bash > calendula.bash
	cd ${WRKSRC} && ${BIN_CMD} completion fish > calendula.fish
	cd ${WRKSRC} && ${BIN_CMD} completion zsh > calendula.zsh

do-install:
	${INSTALL_PROGRAM} ${BIN_CMD} ${DESTDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/calendula.bash ${DESTDIR}${PREFIX}/share/bash-completion/completions/calendula
	${INSTALL_DATA} ${WRKSRC}/calendula.fish ${DESTDIR}${PREFIX}/share/fish/vendor_completions.d/calendula.fish
	${INSTALL_DATA} ${WRKSRC}/calendula.zsh ${DESTDIR}${PREFIX}/share/zsh/site-functions/_calendula

.include "../../lang/rust/cargo.mk"
.include "../../security/openssl/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
