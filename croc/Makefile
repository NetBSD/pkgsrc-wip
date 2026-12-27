# $NetBSD: Makefile,v 1.32 2026/07/08 18:32:31 bsiegert Exp $

DISTNAME=	croc-11.7.5
CATEGORIES=	net
MASTER_SITES=	${MASTER_SITE_GITHUB:=schollz/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	drixter@e-utp.net
HOMEPAGE=	https://schollz.com/tinker/croc6/
COMMENT=	Fast, simple, and secure file transfer between any two computers
LICENSE=	mit

USE_LANGUAGES=	c

CHECK_PIE_SUPPORTED=	no
CHECK_RELRO_SUPPORTED=	no

.include "../../mk/bsd.prefs.mk"

.if ${OPSYS} == "NetBSD"
# The tailscale/wireguard-go module has no NetBSD support: its ipc package
# matches no file (device/uapi.go imports it unconditionally), its tun
# package has no tun_netbsd.go, and the shared tun/tun_bsd.go is not built
# on NetBSD.  Patch it in the module cache, which
# patches/ cannot reach; go list -e populates that cache without building,
# and the build cache is dropped so the pre-patch analysis is not reused.
# The copied tun driver only resolves tun.CreateTUN -- it still issues the
# OpenBSD ioctl -- which is harmless because tailcat runs netstack in
# userspace and never opens a tun(4); net/wireguard-go has the real NetBSD
# driver.  The module version is read from go.mod so it tracks the pin.
pre-build:
	${RUN} cd ${WRKSRC} && ${_ULIMIT_CMD} ${PKGSRC_SETENV} ${MAKE_ENV} \
		${GO} list -e -deps ${GO_BUILD_PATTERN} >/dev/null
	${RUN} wg=`${AWK} '$$1 == "github.com/tailscale/wireguard-go" { print $$1 "@" $$2 }' \
			${WRKSRC}/go.mod`; \
		cd ${WRKDIR}/.gopath/pkg/mod/$$wg && ${CHMOD} -R +w . && \
		${SED} -i -e 's,^//go:build \(.*openbsd\)$$,//go:build \1 || netbsd,' \
			ipc/uapi_bsd.go ipc/uapi_unix.go && \
		${SED} -i -e 's,^//go:build freebsd || openbsd || darwin$$,//go:build freebsd || openbsd || darwin || netbsd,' \
			tun/tun_bsd.go && \
		${CP} tun/tun_openbsd.go tun/tun_netbsd.go
	${RUN} ${RM} -rf ${GO_CACHE_DIR} && ${MKDIR} ${GO_CACHE_DIR}
.endif

post-install:
	${RM} -f ${DESTDIR}${PREFIX}/bin/install
	${RM} -f ${DESTDIR}${PREFIX}/bin/go-peer
	${RM} -f ${DESTDIR}${PREFIX}/bin/sign-message

.include "go-modules.mk"
.include "../../lang/go/go-module.mk"
.include "../../mk/bsd.pkg.mk"
