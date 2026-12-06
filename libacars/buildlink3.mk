# $NetBSD$

BUILDLINK_TREE+=	libacars

.if !defined(LIBACARS_BUILDLINK3_MK)
LIBACARS_BUILDLINK3_MK:=

BUILDLINK_API_DEPENDS.libacars+=	libacars>=2.2.3
BUILDLINK_PKGSRCDIR.libacars?=		../../wip/libacars

.endif	# LIBACARS_BUILDLINK3_MK

BUILDLINK_TREE+=	-libacars
