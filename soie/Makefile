# $NetBSD$

DISTNAME=	0.3.1
PKGNAME=	soie-${DISTNAME}
CATEGORIES=	www
MASTER_SITES=	https://hg.slitaz.org/soie/archive/
DIST_SUBDIR=	soie

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://hg.slitaz.org/soie/
COMMENT=	Lightweight HTML and CSS engine, with JavaScript
LICENSE=	2-clause-bsd

DEPENDS+=	dejavu-ttf-[0-9]*:../../fonts/dejavu-ttf

USE_CC_FEATURES=	c99

WRKSRC=			${WRKDIR}/${PKGNAME_NOREV}
USE_PKGLOCALEDIR=	yes
USE_TOOLS+=		gmake pkg-config
TEST_TARGET=		check
TEST_ENV+=		LD_LIBRARY_PATH=${WRKSRC}/lib

PKGCONFIG_OVERRIDE=		*.pc
PKGCONFIG_OVERRIDE_STAGE=	post-build

# as of 0.3.1
# FAIL tests/paint/jpegsmall.html (got tests/paint/jpegsmall.out.png)
#   first difference at pixel 43,4
# paint: 96 passed, 1 failed

BUILDLINK_TRANSFORM+=	opt:-ldl:${BUILDLINK_LDADD.dl:M*}
# dgettext
LDFLAGS.NetBSD+=	-lintl
# backtrace
LDFLAGS.NetBSD+=	-lexecinfo

.include "../../archivers/brotli/buildlink3.mk"
.include "../../audio/alsa-lib/buildlink3.mk"
.include "../../devel/gettext-lib/buildlink3.mk"
.include "../../devel/zlib/buildlink3.mk"
.include "../../fonts/harfbuzz/buildlink3.mk"
.include "../../graphics/freetype2/buildlink3.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../graphics/libwebp/buildlink3.mk"
.include "../../graphics/png/buildlink3.mk"
.include "../../lang/quickjs-ng/buildlink3.mk"
.include "../../multimedia/ffmpeg9/buildlink3.mk"
.include "../../security/gnutls/buildlink3.mk"
.include "../../x11/libX11/buildlink3.mk"
.include "../../x11/libXext/buildlink3.mk"
.include "../../x11/gtk3/buildlink3.mk"
.include "../../mk/atomic64.mk"
.include "../../mk/dlopen.buildlink3.mk"
.include "../../mk/jpeg.buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
