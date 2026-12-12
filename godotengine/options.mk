# $NetBSD$
PKG_OPTIONS_VAR=		PKG_OPTIONS.godot
PKG_SUPPORTED_OPTIONS=		vulkan
PKG_SUGGESTED_OPTIONS=		vulkan

.include "../../mk/bsd.options.mk"

.if !empty(PKG_OPTIONS:Mvulkan)
.  include "../../graphics/vulkan-loader/buildlink3.mk"
SCONS_BUILD_ARGS+=		vulkan=yes
.else
SCONS_BUILD_ARGS+=		vulkan=no
.endif
