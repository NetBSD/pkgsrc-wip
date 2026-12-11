# $NetBSD$

DISTNAME=	pi_agent_rust-0.9.0
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=Dicklesworthstone/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/Dicklesworthstone/pi_agent_rust/
COMMENT=	High-performance AI coding agent CLI written in Rust
#LICENSE=	MIT License (with OpenAI/Anthropic Rider)

CARGO_GITHUB_CRATES=	ongardie-atomix loom 2b7c402034cc041b5e325384c67bb43bff93c048

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../mk/bsd.pkg.mk"
