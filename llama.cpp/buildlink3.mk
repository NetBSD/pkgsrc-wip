# $NetBSD$

BUILDLINK_TREE+=	llama.cpp

.if !defined(LLAMA.CPP_BUILDLINK3_MK)
LLAMA.CPP_BUILDLINK3_MK:=

BUILDLINK_API_DEPENDS.llama.cpp+=	llama.cpp>=1.1.0
BUILDLINK_PKGSRCDIR.llama.cpp?=		../../wip/llama.cpp

.include "../../math/ggml/buildlink3.mk"
.endif	# LLAMA.CPP_BUILDLINK3_MK

BUILDLINK_TREE+=	-llama.cpp
