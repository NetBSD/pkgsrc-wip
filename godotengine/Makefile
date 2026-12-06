# $NetBSD$
GODOT_VER=	4.7.2
DISTNAME=	godot-${GODOT_VER}-stable
COMMENT=	Godot game engine
LICENSE=	mit
CATEGORIES=	graphics
MASTER_SITES=	${MASTER_SITE_GITHUB:=godotengine/}godot/releases/download/${GODOT_VER}-stable/
EXTRACT_SUFX=	.tar.xz

SUBST_CLASSES+=		prefix
SUBST_STAGE.prefix=	pre-configure
SUBST_MESSAGE.prefix=	Fixing install prefix paths.
SUBST_FILES.prefix=	modules/camera/SCsub platform/linuxbsd/detect.py
SUBST_VARS.prefix=	PREFIX

.include "options.mk"

.include "../../lang/python/pyversion.mk"
BUILD_DEPENDS+=	${PYPKGPREFIX}-scons>=4.0:../../devel/scons4

USE_TOOLS+=	pkg-config
USE_LANGUAGES=	c c++

# TODO: surely there is a better way than this
SCONS_ARGS+=	import_env_vars=CWRAPPERS_CONFIG_DIR,PKG_CONFIG_PATH,PKG_CONFIG_LIBDIR,PKG_CONFIG
do-build:
	cd ${WRKSRC} && scons-${PYVERSSUFFIX} ${SCONS_ARGS}

#
# Install
#

ICON_THEMES=    yes
.include "../../databases/shared-mime-info/mimedb.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../sysutils/desktop-file-utils/desktopdb.mk"

INSTALLATION_DIRS=	bin \
	share/applications share/mime/packages \
	share/icons/hicolor/scalable/apps \
	share/icons/hicolor/scalable/mimetypes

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

.include "../../x11/libX11/buildlink3.mk"
.include "../../x11/libXcursor/buildlink3.mk"
.include "../../x11/libXext/buildlink3.mk"
.include "../../x11/libXfixes/buildlink3.mk"
.include "../../x11/libXi/buildlink3.mk"
.include "../../x11/libXinerama/buildlink3.mk"
.include "../../x11/libXrandr/buildlink3.mk"
.include "../../x11/libXrender/buildlink3.mk"
.include "../../x11/xorgproto/buildlink3.mk"
.include "../../graphics/MesaLib/buildlink3.mk"
.include "../../graphics/glu/buildlink3.mk"
.include "../../audio/pulseaudio/buildlink3.mk"
.include "../../fonts/fontconfig/buildlink3.mk"
.include "../../sysutils/dbus/buildlink3.mk"
.include "../../devel/wayland/buildlink3.mk"
.include "../../devel/wayland-protocols/buildlink3.mk"
.include "../../devel/input-headers/buildlink3.mk"
.include "../../devel/libexecinfo/buildlink3.mk"
.include "../../mk/pthread.buildlink3.mk"

.include "../../mk/bsd.pkg.mk"
