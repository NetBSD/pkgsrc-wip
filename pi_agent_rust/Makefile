# $NetBSD$

DISTNAME=	pi_agent_rust-0.9.0
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=Dicklesworthstone/}
GITHUB_TAG=	v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/Dicklesworthstone/pi_agent_rust/
COMMENT=	High-performance AI coding agent CLI written in Rust
#LICENSE=	MIT License (with OpenAI/Anthropic Rider)

# See, https://github.com/briansmith/ring/issues/1999
.include "../../mk/compiler/i386-sse2.mk"

#RUST_REQ=	1.97
# Upstream claims 1.97 but, this doesn't build with 1.99, see:
# https://github.com/Dicklesworthstone/pi_agent_rust/issues/295

# ftui-runtime uses a nightly feature,  allow it on a non-nightly compiler
# At least this works using Rust-1.101.0beta.5
MAKE_ENV+=	RUSTC_BOOTSTRAP=1

CARGO_GITHUB_CRATES=	ongardie-atomix loom 2b7c402034cc041b5e325384c67bb43bff93c048

.include "cargo-depends.mk"

.include "../../lang/rust/cargo.mk"
.include "../../lang/clang/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
