# $NetBSD$

# The upstream tarball is the whole monorepo (future-agi-<ver>) but this
# package only builds the gateway (agentcc-gateway). Keep the version in one
# place (VERSION below); DISTNAME and PKGNAME are derived from it so updating
# is a one-line change and `make fetch` keeps working.
VERSION=	1.64.0
DISTNAME=	future-agi-${VERSION}
PKGNAME=	agentcc-gateway-${VERSION}
CATEGORIES=	net
MASTER_SITES=	${MASTER_SITE_GITHUB:=future-agi/}
GITHUB_PROJECT=	future-agi
GITHUB_TAG=	v${VERSION}
PAX=		/bin/pax

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/future-agi/future-agi/
COMMENT=	OpenAI-compatible LLM gateway with routing, guardrails, and caching
LICENSE=	apache-2.0

# The gateway is a Go module (github.com/futureagi/agentcc-gateway) that lives
# inside the future-agi monorepo tarball under agentcc-gateway/.
WRKSRC=		${WRKDIR}/${DISTNAME}/agentcc-gateway

MAKE_ENV+=		CGO_ENABLED=0
GO_BUILD_PATTERN=	./cmd/agentcc

USE_LANGUAGES=	# none

EGDIR=			share/examples/agentcc

CONF_FILES+=		${EGDIR}/agentcc.conf ${PKG_SYSCONFDIR}/agentcc.conf
RCD_SCRIPTS=		agentcc

INSTALLATION_DIRS+=	${EGDIR}

post-install:
	${INSTALL_DATA} ${FILESDIR}/agentcc.conf \
		${DESTDIR}${PREFIX}/${EGDIR}/agentcc.conf
	${INSTALL_DATA} ${FILESDIR}/agentcc-failover.conf \
		${DESTDIR}${PREFIX}/${EGDIR}/agentcc-failover.conf
	${INSTALL_DATA} ${WRKSRC}/config.example.yaml \
		${DESTDIR}${PREFIX}/${EGDIR}/config.example.yaml
	${INSTALL_DATA} ${WRKSRC}/config.license_auth.example.yaml \
		${DESTDIR}${PREFIX}/${EGDIR}/config.license_auth.example.yaml

.include "go-modules.mk"

.include "../../lang/go/go-module.mk"
.include "../../mk/bsd.pkg.mk"


# patches/ contains fixes not yet upstream:
#   - patch-internal_routing_failover.go: round-robin (and adaptive while it
#     learns) advanced its counter twice per request when failover is enabled,
#     pinning traffic to one target.
#   - patch-internal_routing_router.go: Router.HasTarget, so the server can
#     tell whether the provider it resolved routes the request's model.
#   - patch-internal_server_handlers.go, patch-internal_server_provider_failover.go:
#     start the failover traversal from the provider the request resolved.
#   - patch-internal_server_adaptive_routing_test.go,
#     patch-internal_server_provider_health_test.go: fail the first routed
#     target, since that target now serves the first attempt.
# Regenerate with: diff -u ... > patches/patch-...  then `make distinfo`.
