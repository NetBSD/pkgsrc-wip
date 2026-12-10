# $NetBSD$

DISTNAME=	terminal-notifier-3.1.0
CATEGORIES=	sysutils
MASTER_SITES=	${MASTER_SITE_GITHUB:=julienXX/}
GITHUB_TAG=	${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/julienXX/terminal-notifier/
COMMENT=	Send User Notifications on macOS from the command-line
# Except for ‘Terminal.icns’, which is a copy of Apple’s Terminal.app icon and
# as such is copyright of Apple.
LICENSE=	mit

USE_LANGUAGES=	c
USE_TOOLS+=	gmake

# This program uses APIs that only exist on macOS.
# Requires macOS 10.14 or higher. (Darwin 18.0.0 or higher)
ONLY_FOR_PLATFORM=	Darwin-1[8-9].*-*
ONLY_FOR_PLATFORM+=	Darwin-[2-9][0-9].*-*

INSTALLATION_DIRS+=	Applications

INSTALL_ENV+=		APPDIR=${DESTDIR}${PREFIX}/Applications

# Upstream makefile lacks a all target.
BUILD_TARGET=		app

.include "../../mk/bsd.pkg.mk"
