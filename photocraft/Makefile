# $NetBSD$

DISTNAME=	photocraft-0.25.0
CATEGORIES=	graphics
MASTER_SITES=	${MASTER_SITE_GITHUB:=storytold/}
GITHUB_TAG=	refs/tags/v${PKGVERSION_NOREV}

MAINTAINER=	pkgsrc-users@NetBSD.org
HOMEPAGE=	https://github.com/storytold/photocraft/
COMMENT=	Layered image editor with PSD support, written in Rust
LICENSE=	mit OR apache-2.0

WRKSRC=		${WRKDIR}/${DISTNAME}

# git+https dependencies from Cargo.lock.  Some crates come from more
# than one revision of the same repository (e.g. winprint.rs from two
# commits), which neither [patch] nor "cargo vendor" can
# express.  Each revision is extracted under ${WRKDIR}/git/<repo>-<rev>
# and git-crate-sources replaces its Cargo source with a directory
# source made of symlinks inside that checkout, so workspace inheritance
# keeps working.  Cargo.toml and Cargo.lock stay untouched.
# Update: list the git sources with
#   grep -o 'git+https://github.com/storytold/[^#"]*' Cargo.lock | sort -u
GIT_CRATES=	craft-libs		a7a019e1a4b923a2cd3d75f367214e3d56f92c6f
GIT_CRATES+=	craft-ai-integrations	d94a3593adcff504eaaad9e5aee4c84fd2f07a72
GIT_CRATES+=	egui.git		3825167ffcd80f99c1c72993f084d7cd86c50ba9
GIT_CRATES+=	harfbuzz.git		cc507829e86aaddaefaf7087a6399dfe76204e77
GIT_CRATES+=	wgpu			d8d7971acc8cf7b42f2f45c0bbea5b089b00274e
GIT_CRATES+=	winit.git		60d49bec0ab21a0f085dd0f89587771d42fdeda4
GIT_CRATES+=	winprint.rs		bedb1ab87a049abb64f3dd1c2f904138f97d2183
.for repo rev in ${GIT_CRATES}
GITHUB_SUBMODULES+=	storytold ${repo:S/.git$//} ${rev} ../git/${repo:S/.git$//}-${rev}
.endfor
RUST_REQ=	1.95.0

# Only the desktop app and the CLI; the default members also pull in xtask.
CARGO_ARGS=	build --release ${DEFAULT_CARGO_ARGS} \
		-p photocraft -p photocraft-cli

# winit and wgpu dlopen libX11/libxkbcommon/libwayland/libEGL at runtime.
RUSTFLAGS+=	-C link-arg=${COMPILER_RPATH_FLAG}${PREFIX}/lib
RUSTFLAGS+=	-C link-arg=${COMPILER_RPATH_FLAG}${X11BASE}/lib
BUILDLINK_PASSTHRU_RPATHDIRS+=	${X11BASE}/lib

USE_TOOLS+=	pax

ICON_THEMES=	yes
APP_ID=		ai.storyteller.photocraft

# The metainfo template carries the version and release date.
SUBST_CLASSES+=		metainfo
SUBST_STAGE.metainfo=	pre-configure
SUBST_FILES.metainfo=	packaging/linux/${APP_ID}.metainfo.xml.in
SUBST_SED.metainfo=	-e 's,@VERSION@,${PKGVERSION_NOREV},g'
SUBST_SED.metainfo+=	-e 's,@DATE@,2026-10-07,g'

INSTALLATION_DIRS+=	bin \
			share/applications \
			share/metainfo \
			share/mime/packages \
			share/doc/photocraft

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
	    ${WRKDIR}/vendor/wgpu-30.0.1/build.rs
	${SED} -i 's/"files":{[^}]*}/"files":{}/' \
	    ${WRKDIR}/vendor/wgpu-30.0.1/.cargo-checksum.json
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
.for b in photocraft photocraft-cli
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
	${INSTALL_DATA} ${WRKSRC}/${f} ${DESTDIR}${PREFIX}/share/doc/photocraft
.endfor

.include "cargo-depends.mk"

.include "../../databases/shared-mime-info/mimedb.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../lang/rust/cargo.mk"
.include "../../mk/bsd.pkg.mk"
