$NetBSD$

--- components/constrained_window/constrained_window_views.orig	2026-11-21 05:47:32.386952489 +0300
+++ components/constrained_window/constrained_window_views.cc	2026-11-21 05:47:32.393523638 +0300
@@ -203,7 +203,7 @@
     // dialogs support autosize.
     bool will_use_custom_frame = views::DialogDelegate::CanSupportCustomFrame(
         parent ? CurrentBrowserModalClient()->GetDialogHostView(parent)
-               : gfx::NativeView());
+               : gfx::NativeView(), gfx::kNullAcceleratedWidget);
     auto dialog = views::BubbleDialogModelHost::CreateModal(
         std::move(dialog_model), ui::mojom::ModalType::kWindow,
         will_use_custom_frame);
