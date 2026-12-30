# $NetBSD$

BUILDLINK_TREE+=	librecast

.if !defined(LIBRECAST_BUILDLINK3_MK)
LIBRECAST_BUILDLINK3_MK:=

BUILDLINK_API_DEPENDS.librecast+=	librecast>=0.12.0
BUILDLINK_PKGSRCDIR.librecast?=		../../devel/librecast
.endif	# LIBRECAST_BUILDLINK3_MK

BUILDLINK_TREE+=	-librecast
