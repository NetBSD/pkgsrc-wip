# $NetBSD: Makefile,v 1.16 2026/05/03 08:33:31 wiz Exp $

.if defined(PREBUILT)
DISTNAME=	bazel-9.3.2-dist-netbsd
PKGNAME=	${DISTNAME:S/-dist-netbsd//}
MASTER_SITES=	${MASTER_SITE_LOCAL}
.else
DISTNAME=	bazel-9.3.2-dist
PKGNAME=	${DISTNAME:S/-dist//}
MASTER_SITES=	${MASTER_SITE_GITHUB:=bazelbuild/}
GITHUB_PROJECT=	bazel
GITHUB_RELEASE=	${PKGVERSION_NOREV}
EXTRACT_SUFX=	.zip
FETCH_USING=	curl
.endif
CATEGORIES=	devel

MAINTAINER=	ryoon@NetBSD.org
HOMEPAGE=	https://bazel.build/
COMMENT=	Fast and correct build automation tool
LICENSE=	apache-2.0

WRKSRC=		${WRKDIR}
USE_TOOLS+=	bash:run pkg-config unzip zip
USE_LANGUAGES=	c c++

RUN_DEPENDS+=	coreutils-[0-9]*:../../sysutils/coreutils

CHECK_PIE_SUPPORTED=	no

USE_JAVA=		yes
USE_JAVA2=		17
PKG_JVMS_ACCEPTED=	openjdk21

REPLACE_BASH+=	*.sh
REPLACE_BASH+=	scripts/*.sh
REPLACE_BASH+=	tools/*.sh
REPLACE_BASH+=	tools/*/*.sh

EXTRA_BAZEL_ARGS+=	--tool_java_runtime_version=local_jdk
EXTRA_BAZEL_ARGS+=	--subcommands
EXTRA_BAZEL_ARGS+=	--jobs=${MAKE_JOBS:U1}
EXTRA_BAZEL_ARGS+=	--copt=-DBAZEL_SYSTEM_BAZELRC_PATH=${PREFIX}/etc/bazel.bazelrc

INSTALLATION_DIRS+=	bin share/examples/bazel

CONF_FILES+=	share/examples/bazel/bazel.bazelrc ${PKG_SYSCONFDIR}/bazel.bazelrc

.if defined(PREBUILT)
do-patch:
	${CP} ${FILESDIR}/upb-bazel-clang.patch ${WRKDIR}/third_party/upb/upb-bazel-clang.patch
.endif

pre-configure:
	${FIND} ${WRKSRC} | ${GREP} '\.orig$$' | xargs ${RM}
	${RM} -r ${WRKDIR}/.cwrapper

do-build:
	cd ${WRKSRC} \
	&& env ${MAKE_ENV} \
		${BASH} ./compile.sh

do-install:
	${INSTALL_SCRIPT} ${WRKSRC}/output/bazel \
		${DESTDIR}${PREFIX}/bin
	${INSTALL_DATA} ${FILESDIR}/bazel.bazelrc \
		${DESTDIR}${PREFIX}/share/examples/bazel/bazel.bazelrc

.include "../../mk/bsd.prefs.mk"
.include "../../lang/clang/buildlink3.mk"
.include "../../lang/python/tool.mk"
.include "../../mk/java-vm.mk"
.if ${OPSYS} == "NetBSD"
EXTRA_BAZEL_ARGS+=	--define=bazel_netbsd=1
EXTRA_BAZEL_ARGS+=	--copt=-DNETBSD_JAVABASE=${PREFIX}/java/openjdk21
EXTRA_BAZEL_ARGS+=	--shell_executable=${PREFIX}/bin/bash
EXTRA_BAZEL_ARGS+=	--action_env=PATH=/usr/pkg/sbin:/usr/pkg/bin:/usr/X11R7/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin
EXTRA_BAZEL_ARGS+=	--noincompatible_strict_action_env
.endif
MAKE_ENV+=		EXTRA_BAZEL_ARGS=${EXTRA_BAZEL_ARGS:Q}

.include "../../mk/bsd.pkg.mk"
