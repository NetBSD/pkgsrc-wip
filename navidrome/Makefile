# $NetBSD$

DISTNAME=	navidrome-0.64.2
GITID=		101145742f4762164202cb4858c9126258bdc463
CATEGORIES=	audio net www
MASTER_SITES=	${MASTER_SITE_GITHUB:=navidrome/}
GITHUB_TAG=	v${PKGVERSION_NOREV}
# use UI assets created for FreeBSD port
SITES.navidrome-v0.64.2.frontend.tar.gz=	https://pkg.freebsd.org/ports-distfiles/
DISTFILES+=	navidrome-v0.64.2.frontend.tar.gz

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://www.navidrome.org/
COMMENT=	Your Personal Streaming Service
LICENSE=	gnu-gpl-v3

DEPENDS+=	ffmpeg9-[0-9]*:../../multimedia/ffmpeg9

USE_LANGUAGES=	c
USE_TOOLS+=	gmake

GO_BUILD_PATTERN=	-tags=netgo,sqlite_fts5
GO_BUILD_PATTERN+=	-ldflags="-X github.com/navidrome/navidrome/consts.gitSha=${GITID} -X github.com/navidrome/navidrome/consts.gitTag=${PKGVERSION_NOREV}"

INSTALLATION_DIRS+=	share/examples/navidrome

DATADIR=	${VARBASE}/lib/navidrome
LOGDIR=		${VARBASE}/log/navidrome

SUBST_CLASSES+=		fix-cfg
SUBST_STAGE.fix-cfg=	pre-configure
SUBST_MESSAGE.fix-cfg=	Adding pkgsrc paths in sample config
SUBST_FILES.fix-cfg=	navidrome.toml
SUBST_SED.fix-cfg+=	-e "s,.LogFile=.*,LogFile=${LOGDIR}/navidrome.log,"
SUBST_SED.fix-cfg+=	-e "s,.FFmpegPath=.*,FFmpegPath=${PREFIX}/bin/ffmpeg9,"

BUILD_DEFS+=		NAVIDROME_USER NAVIDROME_GROUP VARBASE
FILES_SUBST+=		NAVIDROME_USER=${NAVIDROME_USER:Q}
FILES_SUBST+=		NAVIDROME_GROUP=${NAVIDROME_GROUP:Q}
FILES_SUBST+=		DATADIR=${DATADIR:Q}
FILES_SUBST+=		LOGDIR=${LOGDIR:Q}

NAVIDROME_USER?=	navidrome
NAVIDROME_GROUP?=	navidrome
OWN_DIRS_PERMS+=	${DATADIR} ${NAVIDROME_USER} ${NAVIDROME_GROUP} 0700
OWN_DIRS_PERMS+=	${LOGDIR} ${NAVIDROME_USER} ${NAVIDROME_GROUP} 0700
PKG_USERS_VARS+=	NAVIDROME_USER
PKG_GROUPS_VARS+=	NAVIDROME_GROUP
PKG_GROUPS=		${NAVIDROME_GROUP}
PKG_USERS=		${NAVIDROME_USER}:${NAVIDROME_GROUP}
# - no daemon mode
# - spews on stdout/stderr
#RCD_SCRIPTS=		navidrome

CONF_FILES+=	${PREFIX}/share/examples/navidrome/navidrome.toml \
		${PKG_SYSCONFDIR}/navidrome.toml

#.if make(create-asserts)
#ALLOW_NETWORK_ACCESS=	yes
#TOOL_DEPENDS+=		nodejs>=0:../../lang/nodejs
#.endif
#
# maintainer-only: upload the result
# XXX: fails due to missing NetBSD support in one of the gazillion dependencies
#.PHONY: create-assets
#create-assets:
#	cd ${WRKSRC}/ui && \
#		${SETENV} ${MAKE_ENV} npm ci && \
#		${SETENV} ${MAKE_ENV} npm run build -- --outDir=${WRKDIR}/navidrome-fontend
#	cd ${WRKDIR} && \
#		${SETENV} ${MAKE_ENV} tar czf navidrome-${PKGVERSION_NOREV}-fontend.tar.gz navidrome-fontend

post-extract:
	${MV} ${WRKDIR}/navidrome-frontend/* ${WRKSRC}/ui/build/
	${CP} ${FILESDIR}/navidrome.toml ${WRKSRC}

post-install:
	${INSTALL_DATA} ${FILESDIR}/navidrome.toml ${DESTDIR}${PREFIX}/share/examples/navidrome

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
EXTRACT_ONLY+=	navidrome-v0.64.2.frontend.tar.gz
.include "../../mk/bsd.pkg.mk"
