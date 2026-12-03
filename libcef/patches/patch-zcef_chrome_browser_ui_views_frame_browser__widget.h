$NetBSD$

CEF ChromeBrowserWidget uses a deferred initialization model where the
BrowserView is set after construction via SetBrowserView(). The base
BrowserWidget in this Chromium version only accepts BrowserView through
the constructor and keeps it as a private member with no public accessors.

Add a default argument (nullptr) to the constructor so CEF can create the
widget without a BrowserView, add public accessor methods for browser_view_
and browser_frame_view_, and move SelectNativeTheme() from private to
public so CEF's ChromeBrowserWidget can call it.

--- chrome/browser/ui/views/frame/browser_widget.h.orig
+++ chrome/browser/ui/views/frame/browser_widget.h
@@ -58,7 +58,14 @@
 class BrowserWidget : public views::Widget,
                       public views::ContextMenuController {
  public:
-  explicit BrowserWidget(BrowserView* browser_view);
+  explicit BrowserWidget(BrowserView* browser_view = nullptr);
+
+  // CEF: Accessors for deferred initialization model.
+  BrowserView* browser_view() const { return browser_view_; }
+  void SetBrowserView(BrowserView* view) { browser_view_ = view; }
+  void SetBrowserFrameView(BrowserFrameView* view) {
+    browser_frame_view_ = view;
+  }
 
   BrowserWidget(const BrowserWidget&) = delete;
   BrowserWidget& operator=(const BrowserWidget&) = delete;
@@ -137,6 +144,11 @@
   void OnNativeThemeUpdated(ui::NativeTheme* observed_theme) override;
   ui::ColorProviderKey GetColorProviderKey() const override;
 
+  // Select a native theme that is appropriate for the current context. This is
+  // currently only needed for Linux to switch between the regular NativeTheme
+  // and the GTK NativeTheme instance.
+  void SelectNativeTheme();
+
  private:
   void OnTouchUiChanged();
 
@@ -146,7 +158,6 @@
   // Select a native theme that is appropriate for the current context. This is
   // currently only needed for Linux to switch between the regular NativeTheme
   // and the GTK NativeTheme instance.
-  void SelectNativeTheme();
 
   // Regenerate the frame on theme change if necessary. Returns true if
   // regenerated.
