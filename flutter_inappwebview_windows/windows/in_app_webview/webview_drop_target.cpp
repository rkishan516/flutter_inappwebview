#include "../utils/log.h"
#include "webview_drop_target.h"

namespace flutter_inappwebview_plugin
{
  WebViewDropTarget::WebViewDropTarget(HWND window, WebViewHitTest hitTest)
    : window_(window), hitTest_(std::move(hitTest))
  {
  }

  HRESULT WebViewDropTarget::DragEnter(IDataObject* dataObject, DWORD keyState,
    POINTL point, DWORD* effect)
  {
    dataObject_ = dataObject;
    target_ = nullptr;
    moveTo(keyState, point, effect);
    if (auto helper = dropTargetHelper()) {
      POINT screenPoint = { point.x, point.y };
      helper->DragEnter(window_, dataObject, &screenPoint, *effect);
    }
    return S_OK;
  }

  HRESULT WebViewDropTarget::DragOver(DWORD keyState, POINTL point,
    DWORD* effect)
  {
    moveTo(keyState, point, effect);
    if (dropTargetHelper_) {
      POINT screenPoint = { point.x, point.y };
      dropTargetHelper_->DragOver(&screenPoint, *effect);
    }
    return S_OK;
  }

  HRESULT WebViewDropTarget::DragLeave()
  {
    leaveTarget();
    dataObject_ = nullptr;
    if (dropTargetHelper_) {
      dropTargetHelper_->DragLeave();
    }
    return S_OK;
  }

  HRESULT WebViewDropTarget::Drop(IDataObject* dataObject, DWORD keyState,
    POINTL point, DWORD* effect)
  {
    POINT webViewPoint = {};
    auto target = hitTest_({ point.x, point.y }, &webViewPoint);
    if (!target_ || target.get() != target_.get() ||
      FAILED(target_->Drop(dataObject, keyState, webViewPoint, effect))) {
      leaveTarget();
      *effect = DROPEFFECT_NONE;
    }
    target_ = nullptr;
    dataObject_ = nullptr;
    if (dropTargetHelper_) {
      POINT screenPoint = { point.x, point.y };
      dropTargetHelper_->Drop(dataObject, &screenPoint, *effect);
    }
    return S_OK;
  }

  // Draws the drag image that the drag source attached, if any. Created on
  // the first drag, because loading it costs about 2 MB.
  IDropTargetHelper* WebViewDropTarget::dropTargetHelper()
  {
    if (!dropTargetHelperCreated_) {
      dropTargetHelperCreated_ = true;
      failedLog(CoCreateInstance(CLSID_DragDropHelper, nullptr,
        CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dropTargetHelper_)));
    }
    return dropTargetHelper_.get();
  }

  void WebViewDropTarget::moveTo(DWORD keyState, POINTL point, DWORD* effect)
  {
    POINT webViewPoint = {};
    auto target = hitTest_({ point.x, point.y }, &webViewPoint);
    if (target.get() != target_.get()) {
      leaveTarget();
      // Fails when the webview disallows external drops.
      if (target && SUCCEEDED(target->DragEnter(dataObject_.get(), keyState,
        webViewPoint, effect))) {
        target_ = std::move(target);
        return;
      }
    }
    else if (target_ &&
      SUCCEEDED(target_->DragOver(keyState, webViewPoint, effect))) {
      return;
    }
    *effect = DROPEFFECT_NONE;
  }

  void WebViewDropTarget::leaveTarget()
  {
    if (target_) {
      failedLog(target_->DragLeave());
      target_ = nullptr;
    }
  }
}
