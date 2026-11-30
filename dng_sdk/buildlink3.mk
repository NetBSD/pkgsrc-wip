# $NetBSD$

BUILDLINK_TREE+=	dng_sdk

.if !defined(DNG_SDK_BUILDLINK3_MK)
DNG_SDK_BUILDLINK3_MK:=

BUILDLINK_DEPMETHOD.dng_sdk?=	build

BUILDLINK_API_DEPENDS.dng_sdk+=	dng_sdk>=1.7.1.2802
BUILDLINK_PKGSRCDIR.dng_sdk?=	../../wip/dng_sdk

.include "../../graphics/libjxl/buildlink3.mk"
#.include "../../textproc/expat/buildlink3.mk"
.endif	# DNG_SDK_BUILDLINK3_MK

BUILDLINK_TREE+=	-dng_sdk
