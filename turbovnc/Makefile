# $NetBSD$

DISTNAME=	turbovnc-3.3.3
CATEGORIES=	net x11
MASTER_SITES=	${MASTER_SITE_GITHUB:=TurboVNC/}
GITHUB_PROJECT=	turbovnc
GITHUB_RELEASE=	${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/TurboVNC/turbovnc/
COMMENT=	High-speed version of VNC
LICENSE=	gnu-gpl-v2

USE_TOOLS+=	perl pkg-config
USE_LANGUAGES=	c c++

CMAKE_CONFIGURE_ARGS+=	-DJAVA_INCLUDE_PATH2=${PKG_JAVA_HOME}/include/netbsd

REPLACE_PERL+=	unix/vncserver.in

CONFLICTS+=	realvnc-[0-9]*
CONFLICTS+=	tigervnc-[0-9]*
CONFLICTS+=	tightvnc-[0-9]*
CONFLICTS+=	vnc-[0-9]*

INSTALLATION_DIRS+=	share/examples/turbovnc

CONF_FILES+=	${PREFIX}/share/examples/turbovnc/turbovncserver-security.conf ${PKG_SYSCONFDIR}/turbovncserver-security.conf
CONF_FILES+=	${PREFIX}/share/examples/turbovnc/turbovncserver.conf ${PKG_SYSCONFDIR}/turbovncserver.conf

post-install:
	cd ${DESTDIR}${PREFIX} &&${MV} etc/turbovncserver-security.conf etc/turbovncserver.conf share/examples/turbovnc

.include "../../devel/cmake/build.mk"
.include "../../graphics/libjpeg-turbo/buildlink3.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../x11/pixman/buildlink3.mk"
.include "../../x11/libXfont2/buildlink3.mk"
.include "../../x11/xtrans/buildlink3.mk"
.include "../../x11/libxkbfile/buildlink3.mk"
.include "../../x11/libXi/buildlink3.mk"
.include "../../mk/java-vm.mk"
.include "../../mk/mesa.buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
