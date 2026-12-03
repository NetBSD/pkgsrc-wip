# $NetBSD: Makefile,v 1.22 2022/02/10 12:45:43 fcambus Exp $

DISTNAME=	colortail-0.3.5
CATEGORIES=	misc
MASTER_SITES=	${MASTER_SITE_GITHUB:=joakim666/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	drixter@e-utp.net
HOMEPAGE=	https://github.com/joakim666/colortail
COMMENT=	Colour-able replacement for tail(1)
LICENSE=	gnu-gpl-v2

USE_LANGUAGES=	c c++
USE_TOOLS=	autoconf automake autoreconf

GNU_CONFIGURE=		yes

pre-configure:
	cd ${WRKSRC} && sh autogen.sh

.include "../../devel/libgetopt/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
