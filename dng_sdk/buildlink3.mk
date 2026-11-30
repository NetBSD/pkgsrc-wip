# $NetBSD$

BUILDLINK_TREE+=	dng_sdk-dng

.if !defined(DNG_SDK_DNG_BUILDLINK3_MK)
DNG_SDK_DNG_BUILDLINK3_MK:=

BUILDLINK_DEPMETHOD.dng_sdk-dng?=	build

BUILDLINK_API_DEPENDS.dng_sdk-dng+=	dng_sdk-dng>=1.7.1.2802
BUILDLINK_PKGSRCDIR.dng_sdk-dng?=	../../wip/dng_sdk

#.include "../../graphics/libjxl/buildlink3.mk"
#.include "../../textproc/expat/buildlink3.mk"
.endif	# DNG_SDK_DNG_BUILDLINK3_MK

BUILDLINK_TREE+=	-dng_sdk-dng
