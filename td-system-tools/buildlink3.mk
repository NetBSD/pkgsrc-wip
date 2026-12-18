# $NetBSD$

BUILDLINK_TREE+=	td-system-tools

.if !defined(TD_SYSTEM_TOOLS_BUILDLINK3_MK)
TD_SYSTEM_TOOLS_BUILDLINK3_MK:=

BUILDLINK_API_DEPENDS.td-system-tools+=	td-system-tools>=3.0.1
BUILDLINK_PKGSRCDIR.td-system-tools?=	../../wip/td-system-tools

pkgbase := td-system-tools
.include "../../mk/pkg-build-options.mk"

.if ${PKG_BUILD_OPTIONS.td-system-tools:Mtd-system-tools-libsysteminfo}
.  if ${PKG_BUILD_OPTIONS.td-system-tools:Mnls}
.    include "../../devel/gettext-lib/buildlink3.mk"
.  endif
.endif
.endif	# TD_SYSTEM_TOOLS_BUILDLINK3_MK

BUILDLINK_TREE+=	-td-system-tools
