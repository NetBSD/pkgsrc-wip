# $NetBSD$

DISTNAME=	html-to-markdown-2.5.2
CATEGORIES=	textproc
MASTER_SITES=	${MASTER_SITE_GITHUB:=JohannesKaufmann/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	leot@NetBSD.org
HOMEPAGE=	https://html-to-markdown.com/
COMMENT=	Convert HTML to Markdown
LICENSE=	mit

GOFLAGS+=		-ldflags ' \
			-X main.version=${PKGVERSION_NOREV} \
			-X main.commit= \
			-X main.date='
GO_BUILD_PATTERN=	./cli/html2markdown

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
.include "../../mk/bsd.pkg.mk"
