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

  void play(Ts... x) override {
    auto heading = this->heading_.value(x...);
    auto message = this->message_.value(x...);
    auto timeout = this->timeout_ms_.has_value() ? this->timeout_ms_.value(x...) : 0;
    this->parent_->notify_on_screensaver(heading, message, timeout);
  }

 protected:
  NSPanelLovelace *parent_;
};

}  // namespace nspanel_lovelace
}  // namespace esphome