#ifndef FLUTTER_INAPPWEBVIEW_PLUGIN_WEBVIEW_DROP_TARGET_H_
#define FLUTTER_INAPPWEBVIEW_PLUGIN_WEBVIEW_DROP_TARGET_H_

#include <functional>
#include <windows.h>
#include <ShlObj.h>
#include <WebView2.h>
#include <wil/com.h>
#include <wrl.h>

namespace flutter_inappwebview_plugin
{
  // Returns the webview under a screen point and that point in the webview's
  // client pixels, or nullptr when there is none.
  typedef std::function<wil::com_ptr<ICoreWebView2CompositionController3>(
    POINT screenPoint, POINT* webViewPoint)> WebViewHitTest;

  // A visually hosted WebView2 has no window to receive OLE drag and drop, so
  // this target forwards it from the Flutter view window to the webview.
  class WebViewDropTarget : public Microsoft::WRL::RuntimeClass<
    Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>, IDropTarget>
  {
  public:
    WebViewDropTarget(HWND window, WebViewHitTest hitTest);

    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* dataObject, DWORD keyState,
      POINTL point, DWORD* effect) override;
    HRESULT STDMETHODCALLTYPE DragOver(DWORD keyState, POINTL point,
      DWORD* effect) override;
    HRESULT STDMETHODCALLTYPE DragLeave() override;
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* dataObject, DWORD keyState,
      POINTL point, DWORD* effect) override;

  private:
    HWND window_;
    WebViewHitTest hitTest_;
    wil::com_ptr<IDropTargetHelper> dropTargetHelper_;
    bool dropTargetHelperCreated_ = false;
    wil::com_ptr<IDataObject> dataObject_;
    wil::com_ptr<ICoreWebView2CompositionController3> target_;

    IDropTargetHelper* dropTargetHelper();
    void moveTo(DWORD keyState, POINTL point, DWORD* effect);
    void leaveTarget();
  };
}

#endif //FLUTTER_INAPPWEBVIEW_PLUGIN_WEBVIEW_DROP_TARGET_H_
