# $NetBSD$

DISTNAME=	rcheckbook-0.7.2
CATEGORIES=	finance
MASTER_SITES=	${MASTER_SITE_GITHUB:=bryceac/}
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}

MAINTAINER=	tonyhawk2100@gmail.com
HOMEPAGE=	https://rcheckbook.org/
COMMENT=	Simple CLI checkbook ledger
LICENSE=	mit

WRKSRC=	${WRKDIR}/${DISTNAME}

USE_LANGUAGES=	c

.include "cargo-depends.mk"
BUILDLINK_DEPMETHOD.clang= build
.include "../../lang/clang/buildlink3.mk"

INSTALLATION_DIRS+=	bin ${PKGMANDIR}/man1
MAKE_ENV+=		LIBCLANG_PATH=${BUILDLINK_PREFIX.clang}/lib

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/target/release/rcheckbook \
		${DESTDIR}${PREFIX}/bin/rcheckbook
	${RUN} for page in ${WRKSRC}/man/*.1; do \
		${INSTALL_MAN} "$${page}" \
			${DESTDIR}${PREFIX}/${PKGMANDIR}/man1/`basename "$${page}"`; \
	done
.include "../../lang/rust/cargo.mk"
.include "../../mk/bsd.pkg.mk"
