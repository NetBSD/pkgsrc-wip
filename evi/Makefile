# $NetBSD$

DISTNAME=	evi10.0-release
CATEGORIES=	editors
MASTER_SITES=	${MASTER_SITE_CODEBERG:=evi-editor/evi/archive/}

MAINTAINER=	francois@varas-genestier.net
HOMEPAGE=	https://evi-editor.codeberg.page/
COMMENT=	EVi, the programmer's editor
LICENSE=	gnu-gpl-v3

FORTIFY_SUPPORTED=	no

CONFIGURE_ARGS+=	--with-features=huge --enable-gui=no --with-x=no --disable-canberra --disable-libsodium
CONFIGURE_ARGS+=	--enable-multibyte --enable-cscope
CONFIGURE_ARGS+=	--with-compiledby=${MAINTAINER:Q}
CONFIGURE_ARGS+=	--with-tlib=${BUILDLINK_LIBNAME.termcap}


WRKSRC=				${WRKDIR}/evi
GNU_CONFIGURE=			yes
USE_TOOLS+=			pkg-config perl awk
USE_PKGLOCALEDIR=		yes
USE_LANGUAGES=			c c++


CHECK_INTERPRETER_SKIP+=	share/evi/evi100/doc/evi2html.pl
CHECK_INTERPRETER_SKIP+=	share/evi/evi100/tools/efm_filter.pl
CHECK_INTERPRETER_SKIP+=	share/evi/evi100/tools/efm_perl.pl
CHECK_INTERPRETER_SKIP+=	share/evi/evi100/tools/pltags.pl
CHECK_INTERPRETER_SKIP+=	share/evi/evi100/tools/shtags.pl
CHECK_INTERPRETER_SKIP+=	share/evi/evi100/tools/demoserver.py

CHECK_WRKREF_SKIP+=		share/evi/evi100/tools/mve.awk
CHECK_WRKREF_SKIP+=		share/evi/evi100/tools/efm_perl.pl

REPLACE_PERL+=			share/evi/evi100/tools/efm_filter.pl
REPLACE_PERL+=			share/evi/evi100/tools/pltags.pl
REPLACE_PERL+=			share/evi/evi100/tools/shtags.pl
REPLACE.perl.old=		.*/bin/perl
REPLACE.perl.new=		/usr/pkg/bin/perl
REPLACE_AWK+=			share/evi/evi100/tools/mve.awk
REPLACE.awk.old=		.*/bin/awk
REPLACE.awk.new=		/usr/bin/awk

CONFLICTS=		xxd-[0-9]*
PKGCONFIG_OVERRIDE+=	src/libvterm/vterm.pc.in


.include "../../mk/bsd.prefs.mk"
.include "../../mk/defaults/mk.conf"
.include "../../converters/libiconv/buildlink3.mk"
.include "../../graphics/hicolor-icon-theme/buildlink3.mk"
.include "../../mk/bsd.pkg.mk"
