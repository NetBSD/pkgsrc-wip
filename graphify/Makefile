# $NetBSD$

DISTNAME=	graphify-0.9.133
PKGNAME=	${PYPKGPREFIX}-${DISTNAME}
CATEGORIES=	devel
MASTER_SITES=	${MASTER_SITE_GITHUB:=Graphify-Labs/}
GITHUB_PROJECT=	graphify
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}

MAINTAINER=	bartosz.kuzma@gmail.com
HOMEPAGE=	https://graphify.com/
COMMENT=	Shared context of codebase for agents and developers
LICENSE=	apache-2.0

WRKSRC=		${WRKDIR}/${DISTNAME}

DEPENDS+=	${PYPKGPREFIX}-networkx>=3.4:../../math/py-networkx
DEPENDS+=	${PYPKGPREFIX}-numpy>=1.21:../../math/py-numpy
DEPENDS+=	${PYPKGPREFIX}-rapidfuzz>=3.0:../../textproc/py-rapidfuzz
DEPENDS+=	${PYPKGPREFIX}-yaml>=6.0:../../textproc/py-yaml
DEPENDS+=	${PYPKGPREFIX}-tomli>=2.0.1:../../textproc/py-tomli
DEPENDS+=	${PYPKGPREFIX}-openai-[0-9]*:../../wip/py-openai
DEPENDS+=	${PYPKGPREFIX}-tree-sitter>=0.25:../../textproc/py-tree-sitter
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-bash>=0.23:../../wip/py-tree-sitter-bash
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-c-sharp>=0.23:../../wip/py-tree-sitter-c-sharp
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-c>=0.23:../../wip/py-tree-sitter-c
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-cpp>=0.23:../../wip/py-tree-sitter-cpp
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-elixir>=0.3:../../wip/py-tree-sitter-elixir
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-fortran>=0.6:../../wip/py-tree-sitter-fortran
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-go>=0.23:../../wip/py-tree-sitter-go
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-groovy>=0.1:../../wip/py-tree-sitter-groovy
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-java>=0.23:../../wip/py-tree-sitter-java
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-javascript>=0.23:../../wip/py-tree-sitter-javascript
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-json>=0.23:../../wip/py-tree-sitter-json
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-julia>=0.23:../../wip/py-tree-sitter-julia
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-kotlin>=1.0:../../wip/py-tree-sitter-kotlin
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-lua>=0.2:../../wip/py-tree-sitter-lua
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-objc>=3.0:../../wip/py-tree-sitter-objc
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-php>=0.23:../../wip/py-tree-sitter-php
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-powershell>=0.26:../../wip/py-tree-sitter-powershell
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-python>=0.23:../../wip/py-tree-sitter-python
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-ruby>=0.23:../../wip/py-tree-sitter-ruby
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-rust>=0.23:../../wip/py-tree-sitter-rust
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-scala>=0.23:../../wip/py-tree-sitter-scala
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-typescript>=0.23:../../wip/py-tree-sitter-typescript
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-verilog>=1.0:../../wip/py-tree-sitter-verilog
DEPENDS+=	${PYPKGPREFIX}-tree-sitter-zig>=1.0:../../wip/py-tree-sitter-zig

# DEPENDS+=	${PYPKGPREFIX}-tree-sitter-swift>=0.7:../../wip/py-tree-sitter-swift # missing parser.c?

USE_LANGUAGES=	c c++

.include "../../lang/python/wheel.mk"
.include "../../mk/bsd.pkg.mk"
