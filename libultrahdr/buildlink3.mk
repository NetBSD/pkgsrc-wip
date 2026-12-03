# $NetBSD$

BUILDLINK_TREE+=	libultrahdr

.if !defined(LIBULTRAHDR_BUILDLINK3_MK)
LIBULTRAHDR_BUILDLINK3_MK:=

BUILDLINK_API_DEPENDS.libultrahdr+=	libultrahdr>=2.0.2
BUILDLINK_PKGSRCDIR.libultrahdr?=	../../wip/libultrahdr
.endif	# LIBULTRAHDR_BUILDLINK3_MK

BUILDLINK_TREE+=	-libultrahdr
