# $NetBSD$

DISTNAME=	lightcraft-0.24.0
CATEGORIES=	graphics
MASTER_SITES=	${MASTER_SITE_GITHUB:=storytold/}
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/storytold/lightcraft/
COMMENT=	Photo library and raw developer in the style of Lightroom, in Rust
LICENSE=	mit OR apache-2.0

WRKSRC=		${WRKDIR}/${DISTNAME}

# git+https dependencies from Cargo.lock.  Some crates come from more
# than one revision of the same repository (e.g. craft-update from two
# craft-libs commits), which neither [patch] nor "cargo vendor" can
# express.  Each revision is extracted under ${WRKDIR}/git/<repo>-<rev>
# and git-crate-sources replaces its Cargo source with a directory
# source made of symlinks inside that checkout, so workspace inheritance
# keeps working.  Cargo.toml and Cargo.lock stay untouched.
# Update: list the git sources with
#   grep -o 'git+https://github.com/storytold/[^#"]*' Cargo.lock | sort -u
GIT_CRATES=	craft-libs		ef61dfcc77558e2c2caea9664c19b35c31a54456
GIT_CRATES+=	craft-ai-integrations	d94a3593adcff504eaaad9e5aee4c84fd2f07a72
GIT_CRATES+=	egui.git		f911a070a7083bfb9b470d4aa9fd3497fc48a0ca
GIT_CRATES+=	harfbuzz.git		f32ed1e548eaa8852bff47e49a90629a013a2faa
GIT_CRATES+=	winit.git		60d49bec0ab21a0f085dd0f89587771d42fdeda4
GIT_CRATES+=	winprint.rs		08c5460c2874b07cb05ac77a593db10803ac6b05
.for repo rev in ${GIT_CRATES}
GITHUB_SUBMODULES+=	storytold ${repo:S/.git$//} ${rev} ../git/${repo:S/.git$//}-${rev}
.endfor
RUST_REQ=	1.95.0

# Only the desktop app and the CLI; the default members also pull in xtask.
CARGO_ARGS=	build --release ${DEFAULT_CARGO_ARGS} \
		-p lightcraft -p lightcraft-cli

# winit and wgpu dlopen libX11/libxkbcommon/libwayland/libEGL at runtime.
RUSTFLAGS+=	-C link-arg=${COMPILER_RPATH_FLAG}${PREFIX}/lib
RUSTFLAGS+=	-C link-arg=${COMPILER_RPATH_FLAG}${X11BASE}/lib
BUILDLINK_PASSTHRU_RPATHDIRS+=	${X11BASE}/lib

USE_TOOLS+=	pax

ICON_THEMES=	yes
APP_ID=		ai.storyteller.lightcraft

# The metainfo template carries the version and release date.
SUBST_CLASSES+=		metainfo
SUBST_STAGE.metainfo=	pre-configure
SUBST_FILES.metainfo=	packaging/linux/${APP_ID}.metainfo.xml.in
SUBST_SED.metainfo=	-e 's,@VERSION@,${PKGVERSION_NOREV},g'
SUBST_SED.metainfo+=	-e 's,@DATE@,2026-11-02,g'

INSTALLATION_DIRS+=	bin \
			share/applications \
			share/metainfo \
			share/mime/packages \
			share/doc/lightcraft

post-extract: git-crate-sources
.PHONY: git-crate-sources
git-crate-sources: cargo-vendor-crates
.for repo rev in ${GIT_CRATES}
	${RUN} r=${WRKDIR}/git/${repo:S/.git$//}-${rev};			\
	${MKDIR} $$r/.pkgsrc-crates;					\
	${FIND} $$r -name Cargo.toml ! -path '*/.pkgsrc-crates/*' -print |	\
	while read m; do						\
		n=`${AWK} '/^\[package\]/ { p = 1; next } /^\[/ { p = 0 }	\
		    p && /^name *=/ { gsub(/[" ]/, ""); sub("name=", "");	\
		    print; exit }' $$m`;					\
		[ -n "$$n" ] || continue;				\
		[ ! -e $$r/.pkgsrc-crates/$$n ] || continue;		\
		d=`${DIRNAME} $$m`;					\
		${LN} -s $$d $$r/.pkgsrc-crates/$$n;			\
		${ECHO} '{"files":{},"package":null}' > $$d/.cargo-checksum.json; \
	done;								\
	${PRINTF} '[source."git+https://github.com/storytold/%s?rev=%s"]\ngit = "https://github.com/storytold/%s"\nrev = "%s"\nreplace-with = "git-%s"\n[source.git-%s]\ndirectory = "%s"\n' \
	    ${repo} ${rev} ${repo} ${rev} ${rev} ${rev} $$r/.pkgsrc-crates \
	    >> ${WRKDIR}/.cargo/config.toml
.endfor

# Enable the wgpu Vulkan and GLES backends on NetBSD: wgpu and wgpu-core
# gate them behind platform allowlists that omit it, which leaves no
# adapter at runtime.  Same edits as wip/rio.  Each edited file gets its
# .cargo-checksum.json "files" emptied so Cargo skips per-file verification.
pre-configure:
	${SED} -i \
	    -e 's|target_os = "freebsd"), feature = "vulkan")|target_os = "freebsd", target_os = "netbsd"), feature = "vulkan")|' \
	    -e 's|Emscripten), feature = "gles")|Emscripten, target_os = "netbsd"), feature = "gles")|' \
	    ${WRKDIR}/vendor/wgpu-30.0.2/build.rs
	${SED} -i 's/"files":{[^}]*}/"files":{}/' \
	    ${WRKDIR}/vendor/wgpu-30.0.2/.cargo-checksum.json
	${SED} -i \
	    -e 's|target_os = "freebsd") }|target_os = "freebsd", target_os = "netbsd") }|' \
	    ${WRKDIR}/vendor/wgpu-core-30.0.1/build.rs
	${SED} -i \
	    -e "s|'cfg(any(windows, target_os = \"linux\", target_os = \"android\", target_os = \"freebsd\"))'\.dependencies\.wgpu-core-deps|'cfg(any(windows, target_os = \"linux\", target_os = \"android\", target_os = \"freebsd\", target_os = \"netbsd\"))'.dependencies.wgpu-core-deps|" \
	    -e 's|vulkan = \["wgpu-core-deps-windows-linux-android/vulkan"\]|vulkan = ["wgpu-core-deps-windows-linux-android/vulkan", "wgpu-hal/vulkan"]|' \
	    ${WRKDIR}/vendor/wgpu-core-30.0.1/Cargo.toml
	${AWK} '/"wgpu-core-deps-emscripten\/gles",$$/ { print; print "    \"wgpu-hal/gles\","; next } { print }' \
	    ${WRKDIR}/vendor/wgpu-core-30.0.1/Cargo.toml > \
	    ${WRKDIR}/vendor/wgpu-core-30.0.1/Cargo.toml.new
	${MV} ${WRKDIR}/vendor/wgpu-core-30.0.1/Cargo.toml.new \
	    ${WRKDIR}/vendor/wgpu-core-30.0.1/Cargo.toml
	${SED} -i 's/"files":{[^}]*}/"files":{}/' \
	    ${WRKDIR}/vendor/wgpu-core-30.0.1/.cargo-checksum.json
	${SED} -i \
	    -e "s|\[target\.'cfg(any(windows, target_os = \"linux\", target_os = \"android\", target_os = \"freebsd\"))'\.dependencies\.wgpu-hal\]|[dependencies.wgpu-hal]|" \
	    ${WRKDIR}/vendor/wgpu-core-deps-windows-linux-android-30.0.1/Cargo.toml
	${SED} -i 's/"files":{[^}]*}/"files":{}/' \
	    ${WRKDIR}/vendor/wgpu-core-deps-windows-linux-android-30.0.1/.cargo-checksum.json

do-install:
.for b in lightcraft lightcraft-cli
	${INSTALL_PROGRAM} ${WRKSRC}/target/release/${b} ${DESTDIR}${PREFIX}/bin
.endfor
	${INSTALL_DATA} ${WRKSRC}/packaging/linux/${APP_ID}.desktop \
		${DESTDIR}${PREFIX}/share/applications
	${INSTALL_DATA} ${WRKSRC}/packaging/linux/${APP_ID}.mime.xml \
		${DESTDIR}${PREFIX}/share/mime/packages/${APP_ID}.xml
	${INSTALL_DATA} ${WRKSRC}/packaging/linux/${APP_ID}.metainfo.xml.in \
		${DESTDIR}${PREFIX}/share/metainfo/${APP_ID}.metainfo.xml
	cd ${WRKSRC}/assets/app-icon && ${PAX} -rw hicolor \
		${DESTDIR}${PREFIX}/share/icons
.for f in README.md LICENSE-MIT LICENSE-APACHE NOTICE
	${INSTALL_DATA} ${WRKSRC}/${f} ${DESTDIR}${PREFIX}/share/doc/lightcraft
.endfor

.include "cargo-depends.mk"

.include "../../databases/shared-mime-info/mimedb.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../lang/rust/cargo.mk"
.include "../../mk/bsd.pkg.mk"
