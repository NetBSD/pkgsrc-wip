# $NetBSD$

BUILDLINK_TREE+=	cl-async-process

.if !defined(CL_ASYNC_PROCESS_BUILDLINK3_MK)
CL_ASYNC_PROCESS_BUILDLINK3_MK:=

BUILDLINK_API_DEPENDS.cl-async-process+=	cl-async-process>=0.0.1
BUILDLINK_PKGSRCDIR.cl-async-process?=	../../wip/cl-async-process

.endif	# CL_ASYNC_PROCESS_BUILDLINK3_MK

BUILDLINK_TREE+=	-cl-async-process
