$NetBSD$

CEF NetBSD fix: remove 'override' from GetAcceleratedWidget() since it is
not declared virtual in WebContentsModalDialogHost in this Chromium version.

--- cef/libcef/browser/alloy/dialogs/alloy_web_contents_dialog_helper.orig
+++ cef/libcef/browser/alloy/dialogs/alloy_web_contents_dialog_helper.h
@@ -32,7 +32,7 @@
 
   // web_modal::WebContentsModalDialogHost methods:
   gfx::NativeView GetHostView() const override;
-  gfx::AcceleratedWidget GetAcceleratedWidget() const override;
+  gfx::AcceleratedWidget GetAcceleratedWidget() const;
   gfx::Point GetDialogPosition(const gfx::Size& size) override;
   gfx::Size GetMaximumDialogSize() override;
   void AddObserver(web_modal::ModalDialogHostObserver* observer) override;
