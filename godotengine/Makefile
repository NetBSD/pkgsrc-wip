# $NetBSD$

GODOT_VER=	4.7.2
DISTNAME=	godot-${GODOT_VER}-stable
PKGNAME=	godot-${GODOT_VER}
COMMENT=	Godot game engine
LICENSE=	mit
CATEGORIES=	graphics
MASTER_SITES=	${MASTER_SITE_GITHUB:=godotengine/}godot/releases/download/${GODOT_VER}-stable/
EXTRACT_SUFX=	.tar.xz

USE_TOOLS+=	pkg-config
USE_LANGUAGES=	c c++

USE_CXX_FEATURES=	c++17

SUBST_CLASSES+=		prefix
SUBST_STAGE.prefix=	pre-configure
SUBST_MESSAGE.prefix=	Fixing install prefix paths.
SUBST_FILES.prefix=	platform/linuxbsd/detect.py
SUBST_VARS.prefix=	PREFIX

SCONS_BUILD_ARGS+=	import_env_vars=CWRAPPERS_CONFIG_DIR,PKG_CONFIG_PATH,PKG_CONFIG_LIBDIR,PKG_CONFIG
SCONS_BUILD_ARGS+=	linkflags="${LDFLAGS}"
SCONS_BUILD_ARGS+=	builtin_brotli=no
SCONS_BUILD_ARGS+=	builtin_enet=no
SCONS_BUILD_ARGS+=	builtin_freetype=no
SCONS_BUILD_ARGS+=	builtin_glslang=no
SCONS_BUILD_ARGS+=	builtin_graphite=no
SCONS_BUILD_ARGS+=	builtin_harfbuzz=no
SCONS_BUILD_ARGS+=	builtin_libjpeg_turbo=no
SCONS_BUILD_ARGS+=	builtin_libogg=no
SCONS_BUILD_ARGS+=	builtin_libpng=no
SCONS_BUILD_ARGS+=	builtin_libtheora=no
SCONS_BUILD_ARGS+=	builtin_libvorbis=no
SCONS_BUILD_ARGS+=	builtin_libwebp=no
SCONS_BUILD_ARGS+=	builtin_mbedtls=no
SCONS_BUILD_ARGS+=	builtin_miniupnpc=no
SCONS_BUILD_ARGS+=	builtin_pcre2=no
SCONS_BUILD_ARGS+=	builtin_sdl=no
SCONS_BUILD_ARGS+=	builtin_wslay=no
SCONS_BUILD_ARGS+=	builtin_zlib=no
SCONS_BUILD_ARGS+=	builtin_zstd=no

SCONS_DO_INSTALL=	no

.include "options.mk"

INSTALLATION_DIRS+=	bin
INSTALLATION_DIRS+=	share/applications share/mime/packages
INSTALLATION_DIRS+=	share/icons/hicolor/scalable/apps
INSTALLATION_DIRS+=	share/icons/hicolor/scalable/mimetypes

do-install:
	${INSTALL_DATA} ${WRKSRC}/misc/dist/linux/org.godotengine.Godot.desktop ${DESTDIR}${PREFIX}/share/applications/
	${INSTALL_DATA} ${WRKSRC}/misc/dist/linux/org.godotengine.Godot.xml ${DESTDIR}${PREFIX}/share/mime/packages/
	${INSTALL_DATA} ${WRKSRC}/misc/logo/icon.svg ${DESTDIR}${PREFIX}/share/icons/hicolor/scalable/apps/godot.svg
	${INSTALL_DATA} ${WRKSRC}/misc/dist/document_icons/resource.svg ${DESTDIR}${PREFIX}/share/icons/hicolor/scalable/mimetypes/x-godot-resource.svg
	${INSTALL_DATA} ${WRKSRC}/misc/dist/document_icons/scene.svg ${DESTDIR}${PREFIX}/share/icons/hicolor/scalable/mimetypes/x-godot-scene.svg
	${INSTALL_DATA} ${WRKSRC}/misc/dist/document_icons/shader.svg ${DESTDIR}${PREFIX}/share/icons/hicolor/scalable/mimetypes/x-godot-shader.svg
	${INSTALL_DATA} ${WRKSRC}/misc/dist/document_icons/gdscript.svg ${DESTDIR}${PREFIX}/share/icons/hicolor/scalable/mimetypes/x-gdscript.svg
	${INSTALL_DATA} ${WRKSRC}/misc/dist/document_icons/project.svg ${DESTDIR}${PREFIX}/share/icons/hicolor/scalable/mimetypes/x-godot-project.svg
	${INSTALL_PROGRAM} ${WRKSRC}/bin/godot.linuxbsd.editor.x86_64 ${DESTDIR}${PREFIX}/bin/godot

.include "../../databases/shared-mime-info/mimedb.mk"
.include "../../devel/scons4/build.mk"
.include "../../sysutils/desktop-file-utils/desktopdb.mk"
.include "../../archivers/brotli/buildlink3.mk"
.include "../../archivers/zstd/buildlink3.mk"
.include "../../audio/libvorbis/buildlink3.mk"
.include "../../audio/pulseaudio/buildlink3.mk"
.include "../../devel/SDL3/buildlink3.mk"
.include "../../devel/input-headers/buildlink3.mk"
.include "../../devel/libexecinfo/buildlink3.mk"
.include "../../devel/pcre2/buildlink3.mk"
.include "../../devel/wayland-protocols/buildlink3.mk"
.include "../../devel/wayland/buildlink3.mk"
.include "../../devel/zlib/buildlink3.mk"
.include "../../fonts/fontconfig/buildlink3.mk"
.include "../../fonts/harfbuzz-icu/buildlink3.mk"
.include "../../graphics/freetype2/buildlink3.mk"
.include "../../graphics/glslang/buildlink3.mk"
.include "../../graphics/graphite2/buildlink3.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../graphics/libwebp/buildlink3.mk"
.include "../../graphics/png/buildlink3.mk"
.include "../../multimedia/libogg/buildlink3.mk"
.include "../../multimedia/libtheora/buildlink3.mk"
.include "../../net/enet/buildlink3.mk"
.include "../../net/miniupnpc/buildlink3.mk"
.include "../../parallel/spirv-tools/buildlink3.mk"
.include "../../security/mbedtls/buildlink3.mk"
.include "../../sysutils/dbus/buildlink3.mk"
.include "../../www/wslay/buildlink3.mk"
.include "../../mk/jpeg.buildlink3.mk"
.include "../../mk/mesa.buildlink3.mk"
.include "../../mk/pthread.buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
