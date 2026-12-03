$NetBSD$

CEF reconciling patch: CEF changes on top of NetBSD-patched tree.

--- chrome/browser/ui/views/toolbar/toolbar_view.cc.orig
+++ chrome/browser/ui/views/toolbar/toolbar_view.cc
@@ -250,12 +250,14 @@
 
 DEFINE_CLASS_ELEMENT_IDENTIFIER_VALUE(ToolbarView, kToolbarElementId);
 
-ToolbarView::ToolbarView(Browser* browser, BrowserView* browser_view)
+ToolbarView::ToolbarView(Browser* browser,
+                         BrowserView* browser_view,
+                         std::optional<DisplayMode> display_mode)
     : AnimationDelegateViews(this),
       browser_(browser),
       browser_view_(browser_view),
       app_menu_icon_controller_(browser->profile(), this),
-      display_mode_(GetDisplayMode(browser)) {
+      display_mode_(display_mode ? *display_mode : GetDisplayMode(browser)) {
   // WebApp type-browsers set their own ToolbarButtonProvider.
   if (!web_app::AppBrowserController::IsWebApp(browser)) {
     scoped_unowned_user_data_.emplace(browser_->GetUnownedUserDataHost(),
@@ -303,9 +305,24 @@
   if (glic_nudge_controller) {
     glic_nudge_controller->SetToolbarDelegate(/*delegate=*/nullptr);
   }
+
+  // browser_view_->WillDestroyToolbar(); // Not available on NetBSD
 }
 
 void ToolbarView::Init() {
+#if BUILDFLAG(ENABLE_CEF)
+  using ToolbarButtonType = cef::BrowserDelegate::ToolbarButtonType;
+  auto button_visible = [this](ToolbarButtonType type) {
+    if (this->browser_->cef_delegate()) {
+      return this->browser_->cef_delegate()->IsToolbarButtonVisible(type);
+    }
+    return true;
+  };
+#define BUTTON_VISIBLE(type) button_visible(ToolbarButtonType::type)
+#else
+#define BUTTON_VISIBLE(type) true
+#endif
+
 #if defined(USE_AURA)
   // Avoid generating too many occlusion tracking calculation events before this
   // function returns. The occlusion status will be computed only once once this
@@ -325,7 +342,8 @@
   } else {
     location_bar_view = std::make_unique<LocationBarView>(
         browser_, browser_->profile(), browser_->command_controller(), this,
-        display_mode_ != DisplayMode::kNormal);
+        display_mode_ != DisplayMode::kNormal &&
+            !browser_->toolbar_overridden());
   }
 
   // Make sure the toolbar shows by default.
@@ -398,9 +416,11 @@
 
   std::unique_ptr<MediaToolbarButtonView> media_button;
 #if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
-  media_button = std::make_unique<MediaToolbarButtonView>(
-      browser_view_,
-      std::make_unique<MediaToolbarButtonContextualMenu>(browser_));
+  if (BUTTON_VISIBLE(kMedia)) {
+    media_button = std::make_unique<MediaToolbarButtonView>(
+        browser_view_,
+        std::make_unique<MediaToolbarButtonContextualMenu>(browser_));
+  }
 #endif
 
   // Always add children in order from left to right, for accessibility.
@@ -502,7 +522,7 @@
   }
 
   if (!base::FeatureList::IsEnabled(tabs::kHorizontalTabStripComboButton) &&
-      features::HasTabSearchToolbarButton()) {
+      features::HasTabSearchToolbarButton() && BUTTON_VISIBLE(kTabSearch)) {
     CHECK(!features::IsWebUIPinnedToolbarActionsEnabled())
         << "WebUIPinnedToolbarActions does not support "
            "CreatePermanentButtonFor, consider enabling "
@@ -538,7 +558,8 @@
   // Only show the Battery Saver button when it is not controlled by the OS. On
   // ChromeOS the battery icon in the shelf shows the same information.
   if (!performance_manager::user_tuning::IsBatterySaverModeManagedByOS() &&
-      !features::IsWebUIBatterySaverButtonEnabled()) {
+      !features::IsWebUIBatterySaverButtonEnabled() &&
+      BUTTON_VISIBLE(kBatterySaver)) {
     battery_saver_button_ =
         AddChildView(std::make_unique<BatterySaverButton>(browser_view_));
   }
@@ -603,7 +624,7 @@
                                  browser_->profile()->IsGuestSession() ||
                                  browser_->profile()->IsRegularProfile();
 #endif
-    avatar_->SetVisible(show_avatar_toolbar_button);
+    avatar_->SetVisible(show_avatar_toolbar_button && BUTTON_VISIBLE(kAvatar));
   }
 
   overflow_button_ = AddChildView(std::make_unique<OverflowButton>());
