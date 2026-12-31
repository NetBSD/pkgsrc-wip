$NetBSD$

Enable the XIM status-window code path and the 64-bit big-endian Window
handling on BSD (_ALLBSD_SOURCE), as jdk25u does.

--- src/java.desktop/unix/native/libawt_xawt/awt/awt_InputMethod.c.orig	2026-12-22 08:37:35.926154392 +0300
+++ src/java.desktop/unix/native/libawt_xawt/awt/awt_InputMethod.c	2026-12-22 08:37:35.929911810 +0300
@@ -55,7 +55,7 @@
                                 XIMPreeditDrawCallbackStruct *);
 static void PreeditCaretCallback(XIC, XPointer,
                                  XIMPreeditCaretCallbackStruct *);
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
 static void StatusStartCallback(XIC, XPointer, XPointer);
 static void StatusDoneCallback(XIC, XPointer, XPointer);
 static void StatusDrawCallback(XIC, XPointer,
@@ -69,7 +69,7 @@
 #define PreeditDoneIndex        1
 #define PreeditDrawIndex        2
 #define PreeditCaretIndex       3
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
 #define StatusStartIndex        4
 #define StatusDoneIndex         5
 #define StatusDrawIndex         6
@@ -87,14 +87,14 @@
     (XIMProc)PreeditDoneCallback,
     (XIMProc)PreeditDrawCallback,
     (XIMProc)PreeditCaretCallback,
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     (XIMProc)StatusStartCallback,
     (XIMProc)StatusDoneCallback,
     (XIMProc)StatusDrawCallback,
 #endif
 };
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
 #define MAX_STATUS_LEN  100
 typedef struct {
     Window   w;                /*status window id        */
@@ -205,7 +205,7 @@
     jbNewXimClient_ExtendedInputContext ic_passive;     /* X Input Context for passive clients */
     jobject                             x11inputmethod; /* global ref to X11InputMethod instance */
                                                         /* associated with the XIC */
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     StatusWindow                        *statusWindow;  /* our own status window  */
 #endif
     char                                *lookup_buf;    /* buffer used for XmbLookupString */
@@ -260,7 +260,7 @@
 static void setX11InputMethodData(JNIEnv *, jobject, X11InputMethodData *);
 static void destroyX11InputMethodData(JNIEnv *, X11InputMethodData *);
 static void freeX11InputMethodData(JNIEnv *, X11InputMethodData *);
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
 static Window getParentWindow(Window);
 #endif
 
@@ -463,7 +463,7 @@
 static void
 freeX11InputMethodData(JNIEnv *env, X11InputMethodData *pX11IMData)
 {
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     if (pX11IMData->statusWindow != NULL){
         StatusWindow *sw = pX11IMData->statusWindow;
         XFreeGC(awt_display, sw->lightGC);
@@ -565,7 +565,7 @@
     pX11IMData = getX11InputMethodData(env, currentX11InputMethodInstance);
 
     if (pX11IMData == NULL) {
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
         return False;
 #else
         return result;
@@ -573,7 +573,7 @@
     }
 
     if ((ic = pX11IMData->current_ic) == (XIC)0){
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
         return False;
 #else
         return result;
@@ -670,7 +670,7 @@
     return result;
 }
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
 static StatusWindow *createStatusWindow(Window parent) {
     StatusWindow *statusWindow;
     XSetWindowAttributes attrib;
@@ -950,7 +950,7 @@
         }
     }
 }
-#endif  /* __linux__ */
+#endif  /* __linux__ || _ALLBSD_SOURCE */
 
 
 // ===================================================== JBR-2460 =====================================================
@@ -1025,7 +1025,7 @@
 
     on_the_spot_styles |= XIMStatusNothing;
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     /*kinput does not support XIMPreeditCallbacks and XIMStatusArea
       at the same time, so use StatusCallback to draw the status
       ourself
@@ -1036,7 +1036,7 @@
             break;
         }
     }
-#endif /* __linux__ */
+#endif /* __linux__ || _ALLBSD_SOURCE */
 
     for (i = 0; i < im_styles->count_styles; i++) {
         active_styles |= im_styles->supported_styles[i] & on_the_spot_styles;
@@ -1094,7 +1094,7 @@
                         NULL);
         if (preedit == (XVaNestedList)NULL)
             goto err;
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
         /*always try XIMStatusCallbacks for active client...*/
         {
             status = (XVaNestedList)XVaCreateNestedList(0,
@@ -1117,7 +1117,7 @@
             XFree((void *)status);
             XFree((void *)preedit);
         }
-#else /* !__linux__ */
+#else /* !__linux__ && !_ALLBSD_SOURCE */
         pX11IMData->ic_active.xic = XCreateIC(X11im,
                                           XNClientWindow, w,
                                           XNFocusWindow, w,
@@ -1126,7 +1126,7 @@
                                           NULL);
         pX11IMData->ic_active.inputStyle = active_styles;
         XFree((void *)preedit);
-#endif /* __linux__ */
+#endif /* __linux__ || _ALLBSD_SOURCE */
     } else {
         pX11IMData->ic_active.xic = XCreateIC(X11im,
                                           XNClientWindow, w,
@@ -1348,7 +1348,7 @@
     /* printf("Native: PreeditCaretCallback(%p, %p, %p)\n", ic, client_data, pre_caret); */
 }
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
 static void
 StatusStartCallback(XIC ic, XPointer client_data, XPointer call_data)
 {
@@ -1441,7 +1441,7 @@
  finally:
     AWT_UNLOCK();
 }
-#endif /* __linux__ */
+#endif /* __linux__ || _ALLBSD_SOURCE */
 
 static void CommitStringCallback(XIC ic, XPointer client_data, XPointer call_data) {
     /* printf("Native: CommitStringCallback(%p, %p, %p)\n", ic, client_data, call_data); */
@@ -1537,14 +1537,14 @@
 /* Use IMInstantiate call back only on Linux, as there is a bug in Solaris
    (4768335)
 */
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     registered = XRegisterIMInstantiateCallback(dpy, NULL, NULL,
                      NULL, (XIDProc)OpenXIMCallback, NULL);
     if (!registered) {
         /* directly call openXIM callback */
 #endif
         OpenXIMCallback(dpy, NULL, NULL);
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     }
 #endif
 
@@ -1580,9 +1580,9 @@
 
     globalRef = (*env)->NewGlobalRef(env, this);
     pX11IMData->x11inputmethod = globalRef;
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     pX11IMData->statusWindow = NULL;
-#endif /* __linux__ */
+#endif /* __linux__ || _ALLBSD_SOURCE */
 
     pX11IMData->lookup_buf = 0;
     pX11IMData->lookup_buf_len = 0;
@@ -1743,14 +1743,14 @@
         setXICFocus(pX11IMData->current_ic, req);
         currentX11InputMethodInstance = pX11IMData->x11inputmethod;
         currentFocusWindow =  w;
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
         if (active && pX11IMData->statusWindow && pX11IMData->statusWindow->on)
             onoffStatusWindow(pX11IMData, w, True);
 #endif
     } else {
         currentX11InputMethodInstance = NULL;
         currentFocusWindow = 0;
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
         onoffStatusWindow(pX11IMData, 0, False);
         if (pX11IMData->current_ic != NULL)
 #endif
@@ -1889,7 +1889,7 @@
 JNIEXPORT void JNICALL Java_sun_awt_X11InputMethodBase_turnoffStatusWindow
   (JNIEnv *env, jobject this)
 {
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     X11InputMethodData *pX11IMData;
     StatusWindow *statusWindow;
 
@@ -2004,7 +2004,7 @@
     X11InputMethodData *pX11IMData;
     char * ret = NULL;
     XVaNestedList   pr_atrb;
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     Boolean calledXSetICFocus = False;
 #endif
 
@@ -2016,14 +2016,14 @@
         return JNI_FALSE;
     }
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     if (NULL != pX11IMData->statusWindow) {
         Window focus = 0;
         int revert_to;
         Window w = 0;
         XGetInputFocus(awt_display, &focus, &revert_to);
         XGetICValues(pX11IMData->current_ic, XNFocusWindow, &w, NULL);
-#if defined(_LP64) && !defined(_LITTLE_ENDIAN)
+#if defined(_LP64) && ((defined(__linux__) && !defined(_LITTLE_ENDIAN)) || (defined(_ALLBSD_SOURCE) && _BYTE_ORDER == _BIG_ENDIAN))
         // On 64bit BigEndian,
         // Window value may be stored on high 32bit by XGetICValues via XIM
         if (w > 0xffffffffUL) w = w >> 32;
@@ -2044,7 +2044,7 @@
                   NULL);
     ret = XSetICValues(pX11IMData->current_ic, XNPreeditAttributes, pr_atrb, NULL);
     XFree((void *)pr_atrb);
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     if (calledXSetICFocus) {
         XSetICFocus(pX11IMData->ic_active.xic);
     }
@@ -2092,7 +2092,7 @@
     ret = XGetICValues(pX11IMData->current_ic, XNPreeditAttributes, pr_atrb, NULL);
     XFree((void *)pr_atrb);
     AWT_UNLOCK();
-#if defined(__linux__) && defined(_LP64) && !defined(_LITTLE_ENDIAN)
+#if defined(_LP64) && ((defined(__linux__) && !defined(_LITTLE_ENDIAN)) || (defined(_ALLBSD_SOURCE) && _BYTE_ORDER == _BIG_ENDIAN))
     // On 64bit BigEndian,
     // XIMPreeditState value may be stored on high 32bit by XGetICValues via XIM
     if (state > 0xffffffffUL) state = state >> 32;
@@ -2111,7 +2111,7 @@
 JNIEXPORT void JNICALL Java_sun_awt_X11_XInputMethod_adjustStatusWindow
   (JNIEnv *env, jobject this, jlong window)
 {
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
     AWT_LOCK();
     adjustStatusWindow(window);
     AWT_UNLOCK();
@@ -2182,7 +2182,7 @@
     jbNewXimClient_moveImCandidatesWindow(xic, location);
 }
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(_ALLBSD_SOURCE)
 static Window getParentWindow(Window w)
 {
     Window root=None, parent=None, *ignore_children=NULL;
