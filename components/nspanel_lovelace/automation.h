#pragma once

#include <utility>
#include "esphome/core/component.h"
#include "esphome/core/automation.h"

#include "nspanel_lovelace.h"

namespace esphome {
namespace nspanel_lovelace {

class NSPanelLovelaceMsgIncomingTrigger : public Trigger<std::string> {
 public:
  explicit NSPanelLovelaceMsgIncomingTrigger(NSPanelLovelace *parent) {
    parent->add_incoming_msg_callback([this](const std::string &value) { this->trigger(value); });
  }
};

template<typename... Ts>
class NotifyOnScreensaverAction : public Action<Ts...> {
 public:
  NotifyOnScreensaverAction(NSPanelLovelace *parent) : parent_(parent) {}

  TEMPLATABLE_VALUE(std::string, heading)
  TEMPLATABLE_VALUE(std::string, message)
  TEMPLATABLE_VALUE(uint32_t, timeout_ms)

  void play(const Ts &...x) override {
    auto heading = this->heading_.value(x...);
    auto message = this->message_.value(x...);
    auto timeout = this->timeout_ms_.has_value() ? this->timeout_ms_.value(x...) : 0;
    this->parent_->notify_on_screensaver(heading, message, timeout);
  }

 protected:
  NSPanelLovelace *parent_;
};

template<typename... Ts>
class SetDisplayBrightnessAction : public Action<Ts...> {
 public:
  SetDisplayBrightnessAction(NSPanelLovelace *parent) : parent_(parent) {}

  TEMPLATABLE_VALUE(uint8_t, active)
  TEMPLATABLE_VALUE(uint8_t, inactive)

  void play(const Ts &...x) override {
    auto active = this->active_.has_value() ? this->active_.value(x...) : UINT8_MAX;
    auto inactive = this->inactive_.has_value() ? this->inactive_.value(x...) : UINT8_MAX;
    this->parent_->set_display_dim(inactive, active);
  }

 protected:
  NSPanelLovelace *parent_;
};

template<typename... Ts>
class UploadTftAction : public Action<Ts...> {
 public:
  UploadTftAction(NSPanelLovelace *parent) : parent_(parent) {}

  TEMPLATABLE_VALUE(std::string, url)

  void play(const Ts &...x) override {
    auto url = this->url_.value(x...);
    this->parent_->upload_tft(url);
  }

 protected:
  NSPanelLovelace *parent_;
};

}  // namespace nspanel_lovelace
}  // namespace esphome