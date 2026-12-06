# $NetBSD$

DISTNAME=	ocicl-2.21.0
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=ocicl/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	ktnb@NetBSD.org
HOMEPAGE=	https://github.com/ocicl/ocicl/
COMMENT=	Modern ASDF system distribution and management tool for Common Lisp
LICENSE=	mit

WRKSRC=	${WRKDIR}/${DISTNAME}

DEPENDS+=	sbcl-[0-9]*:../../lang/sbcl

USE_TOOLS+=		pax
# if it fails to build and you have many jobs, it seems to get stuck
# making if running in a bulk build or update using something like
# pkgtools/pkg_rolling-replace.
MAKE_JOBS_SAFE=		NO
MKPIE_SUPPORTED=	no
CHECK_RELRO_SKIP+=	bin/ocicl
INSTALL_UNSTRIPPED=	yes

INSTALLATION_DIRS+=	bin share/ocicl

SUBST_CLASSES+=		templateshare
SUBST_SED.templateshare+=	-e "s,%PKGSRC_SHARE%,${PREFIX}/share/ocicl/templates,g"
SUBST_FILES.templateshare+=	src/ocicl.lisp
SUBST_STAGE.templateshare=	pre-build
SUBST_MESSAGE.templateshare=	Add the pkgsrc ocicl share directory to the templates list


# Use symlinks so ASDF finds system dependencies
pre-configure:
	find ${WRKDIR} -type f -name \*.asd -a \! -name stumpwm.asd \
		-exec ln -s {} ${WRKSRC} \;

# Warning shouldn't fail the build
# https://bugs.launchpad.net/sbcl/+bug/2090967
pre-build:
	${ECHO} '(declaim (sb-ext:muffle-conditions cl:warning))' \
		> ${WRKDIR}/.home/.sbclrc

do-build:
	cd ${WRKSRC} && OCICL_PREFIX=${DESTDIR}/${PREFIX} \
		XDG_CACHE_HOME=${WRKDIR} XDG_DATA_HOME=${WRKDIR} \
		${PREFIX}/bin/sbcl --load setup.lisp

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/ocicl ${DESTDIR}${PREFIX}/bin/
	cd ${WRKDIR}/ocicl && ${PAX} -rw . ${DESTDIR}${PREFIX}/share/ocicl

.include "../../mk/bsd.pkg.mk"
