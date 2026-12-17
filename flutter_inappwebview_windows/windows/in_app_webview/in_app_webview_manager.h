#ifndef FLUTTER_INAPPWEBVIEW_PLUGIN_IN_APP_WEBVIEW_MANAGER_H_
#define FLUTTER_INAPPWEBVIEW_PLUGIN_IN_APP_WEBVIEW_MANAGER_H_

#include <flutter/method_channel.h>
#include <flutter/standard_message_codec.h>
#include <map>
#include <string>
#include <variant>
#include <vector>
#include <wil/com.h>
#include <winrt/base.h>

#include "../custom_platform_view/custom_platform_view.h"
#include "../custom_platform_view/graphics_context.h"
#include "../custom_platform_view/util/rohelper.h"
#include "../flutter_inappwebview_windows_plugin.h"
#include "../types/channel_delegate.h"
#include "../types/new_window_requested_args.h"
#include "webview_drop_target.h"
#include "windows.ui.composition.h"

namespace flutter_inappwebview_plugin
{
  class InAppWebViewManager : public ChannelDelegate
  {
  public:
    static inline const std::string METHOD_CHANNEL_NAME = "com.pichillilorenzo/flutter_inappwebview_manager";

    const FlutterInappwebviewWindowsPlugin* plugin;
    std::map<uint64_t, std::unique_ptr<CustomPlatformView>> webViews;
    std::map<std::string, std::unique_ptr<CustomPlatformView>> keepAliveWebViews;
    std::map<int64_t, std::unique_ptr<NewWindowRequestedArgs>> windowWebViews;
    int64_t windowAutoincrementId = 0;

    bool isSupported() const { return valid_; }
    // Empty when supported, otherwise which check failed.
    std::string graphicsCaptureUnsupportedReason();
    GraphicsContext* graphics_context() const
    {
      return graphics_context_.get();
    };
    rx::RoHelper* rohelper() const { return rohelper_.get(); }
    winrt::com_ptr<ABI::Windows::UI::Composition::ICompositor> compositor() const
    {
      return compositor_;
    }

    InAppWebViewManager(const FlutterInappwebviewWindowsPlugin* plugin);
    ~InAppWebViewManager();

    void HandleMethodCall(
      const flutter::MethodCall<flutter::EncodableValue>& method_call,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);

    void createInAppWebView(const flutter::EncodableMap* arguments, std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
    void disposeKeepAlive(const std::string& keepAliveId);
  private:
    // (Re)initializes the shared graphics context, retrying device creation
    // when an earlier attempt failed. Returns whether it is now valid.
    bool ensureValidGraphicsContext();

    std::vector<InAppWebView*> inAppWebViews() const;
    wil::com_ptr<ICoreWebView2CompositionController3> webViewAt(HWND window,
      POINT screenPoint, POINT* webViewPoint) const;
    void registerDropTarget(HWND window);
    // Revokes drop targets of windows that no longer host a webview.
    void revokeUnusedDropTargets();
    void revokeDropTarget(HWND window);
    // Not revoked: the engine destroys the view while tearing its window
    // down, and RevokeDragDrop can dispatch messages that re-enter it.
    void forgetDropTarget(HWND window);
    // A window can be destroyed before its webviews are disposed.
    static LRESULT CALLBACK dropTargetWindowProc(HWND window, UINT message,
      WPARAM wParam, LPARAM lParam, UINT_PTR subclassId, DWORD_PTR refData);
    std::map<HWND, Microsoft::WRL::ComPtr<IDropTarget>> dropTargets_;

    // Never destroyed: releasing the D3D device or uninitializing WinRT during
    // DLL unload at process exit crashes some GPU drivers.
    inline static std::shared_ptr<rx::RoHelper>& rohelper_ =
      *new std::shared_ptr<rx::RoHelper>();
    inline static winrt::com_ptr<ABI::Windows::System::IDispatcherQueueController>&
      dispatcher_queue_controller_ = *new winrt::com_ptr<
      ABI::Windows::System::IDispatcherQueueController>();
    inline static std::unique_ptr<GraphicsContext>& graphics_context_ =
      *new std::unique_ptr<GraphicsContext>();
    inline static winrt::com_ptr<ABI::Windows::UI::Composition::ICompositor> compositor_;
    WNDCLASS windowClass_ = {};
    inline static bool valid_ = false;
    // Why ensureValidGraphicsContext last failed, sent to Dart with the error.
    inline static std::string graphics_context_error_;
  };
}
#endif //FLUTTER_INAPPWEBVIEW_PLUGIN_IN_APP_WEBVIEW_MANAGER_H_