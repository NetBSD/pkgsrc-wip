# $NetBSD$

DISTNAME=		Aseprite-v1.3.18.6-Source
PKGNAME=		${DISTNAME:S,-v,-,:S,-Source,,:S,A,a,}
CATEGORIES=		graphics
MASTER_SITES=		${MASTER_SITE_GITHUB:=aseprite/}
GITHUB_PROJECT=		aseprite
GITHUB_RELEASE=		v${PKGVERSION_NOREV}
GITHUB_SUBMODULES+=	aseprite skia m124-08a5439a6b third_party
EXTRACT_SUFX=		.zip

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/aseprite/aseprite/
COMMENT=	Animated sprite editor & pixel art tool
LICENSE=	aseprite-license

WRKSRC=		${WRKDIR}
USE_TOOLS+=	pkg-config
USE_LANGUAGES=	c c++

post-extract:
	${MV} ${WRKSRC}/third_party/skia-m124-08a5439a6b ${WRKSRC}/third_party/skia

CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_CMARK=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_CURL=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_FREETYPE=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_GIFLIB=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_HARFBUZZ=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_LIBARCHIVE=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_LIBPNG=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_PIXMAN=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_TINYXML=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_WEBP=ON
CMAKE_CONFIGURE_ARGS+=	-DUSE_SHARED_ZLIB=ON
CMAKE_CONFIGURE_ARGS+=	-DLAF_WITH_EXAMPLES=OFF
CMAKE_CONFIGURE_ARGS+=	-DLAF_WITH_TESTS=OFF

post-install:
.for i in include lib/libTiny* lib/libtga*
	${RM} -rf ${DESTDIR}${PREFIX}/${i}
.endfor

.include "../../devel/cmake/build.mk"
.include "../../archivers/libarchive/buildlink3.mk"
.include "../../archivers/lz4/buildlink3.mk"
.include "../../archivers/zstd/buildlink3.mk"
.include "../../devel/zlib/buildlink3.mk"
.include "../../fonts/harfbuzz/buildlink3.mk"
.include "../../graphics/freetype2/buildlink3.mk"
.include "../../graphics/giflib/buildlink3.mk"
.include "../../graphics/libwebp/buildlink3.mk"
.include "../../graphics/png/buildlink3.mk"
.include "../../mk/jpeg.buildlink3.mk"
.include "../../textproc/cmark/buildlink3.mk"
.include "../../textproc/tinyxml2/buildlink3.mk"
.include "../../www/curl/buildlink3.mk"
.include "../../x11/libxcb/buildlink3.mk"
.include "../../x11/libX11/buildlink3.mk"
.include "../../x11/libXext/buildlink3.mk"
.include "../../x11/libXcursor/buildlink3.mk"
.include "../../x11/libXi/buildlink3.mk"
.include "../../x11/libXrandr/buildlink3.mk"
.include "../../x11/pixman/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
