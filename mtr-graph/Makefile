# $NetBSD$

CATEGORIES=	net
PKGBASE=	mtr085
PKGVERSION=	348
PKGREVISION=	1
DISTNAME=	${PKGBASE}-${PKGVERSION}

MASTER_SITES=	${MASTER_SITE_GITHUB:=yvs2014/}
GITHUB_TAG=	88c6bafaa9c2de1fcd9207f67b32ef217bc7c835

MAINTAINER=	pkgsrc-users@NetBSD.org
COMMENT=	Work-in-progress: mtr v0.85 fork for testing extra features
LICENSE=	gnu-gpl-v2
USE_LANGUAGES=	c

CONFLICTS=	mtr-[0-9]*

USE_TOOLS+=		pkg-config
INSTALLATION_DIRS=	${PKGMANDIR}/man8 sbin share/doc/mtr

MESON_ARGS+=	-DSBIN=true

.include "options.mk"

## mtr085 is used for testing extra features only, see mtr SECURITY notes
#
#SPECIAL_PERMS=	sbin/mtr ${SETUID_ROOT_PERMS}

post-install:
	${INSTALL_DATA} ${WRKSRC}/SECURITY ${DESTDIR}${PREFIX}/share/doc/mtr

.include "../../devel/meson/build.mk"
.include "../../mk/curses.buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
