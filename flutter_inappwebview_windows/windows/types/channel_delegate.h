#ifndef FLUTTER_INAPPWEBVIEW_PLUGIN_CHANNEL_DELEGATE_H_
#define FLUTTER_INAPPWEBVIEW_PLUGIN_CHANNEL_DELEGATE_H_

#include <flutter/method_channel.h>

namespace flutter_inappwebview_plugin
{
  class ChannelDelegate
  {
    using FlutterMethodChannel = std::shared_ptr<flutter::MethodChannel<flutter::EncodableValue>>;

  public:
    FlutterMethodChannel channel;
    flutter::BinaryMessenger* messenger;

    ChannelDelegate(flutter::BinaryMessenger* messenger, const std::string& name);
    virtual ~ChannelDelegate();

    virtual void HandleMethodCall(
      const flutter::MethodCall<flutter::EncodableValue>& method_call,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);

    void UnregisterMethodCallHandler() const;

    // Drops the reply if it arrives after this delegate, and the object that
    // owns it, has been destroyed.
    void InvokeMethod(const std::string& method,
      std::unique_ptr<flutter::EncodableValue> arguments,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) const;

  private:
    std::shared_ptr<bool> alive_ = std::make_shared<bool>(true);
  };
}

#endif //FLUTTER_INAPPWEBVIEW_PLUGIN_CHANNEL_DELEGATE_H_