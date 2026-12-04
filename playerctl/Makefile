# $NetBSD$

DISTNAME=	playerctl-2.4.1
CATEGORIES=	multimedia
MASTER_SITES=	${MASTER_SITE_GITHUB:=altdesktop/}
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}

MAINTAINER=	m.v.araujo.daniel@gmail.com
HOMEPAGE=	https://github.com/altdesktop/playerctl/
COMMENT=	Command-line controller and library for MPRIS media players
LICENSE=	gnu-lgpl-v3

WRKSRC=		${WRKDIR}/${DISTNAME}

USE_LANGUAGES=	c
USE_TOOLS+=	pkg-config

MESON_ARGS+=	-Dgtk-doc=false
MESON_ARGS+=	-Dbash-completions=true
MESON_ARGS+=	-Dzsh-completions=true

TOOL_DEPENDS+=	glib2-tools-[0-9]*:../../devel/glib2-tools
TOOL_DEPENDS+=	gdbus-codegen-[0-9]*:../../devel/gdbus-codegen
DEPENDS+=	glib2-introspection-[0-9]*:../../devel/glib2-introspection

.include "../../devel/meson/build.mk"
.include "../../devel/glib2/buildlink3.mk"
.include "../../devel/gobject-introspection/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
