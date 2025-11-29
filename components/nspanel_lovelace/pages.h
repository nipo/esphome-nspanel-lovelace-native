#pragma once

#include "page_base.h"
#include "page_items.h"
#include "page_visitor.h"
#include <memory>
#include <stdint.h>
#include <string>
#include <vector>

namespace esphome {
namespace nspanel_lovelace {

/*
 * =============== Screensaver ===============
 */

class Screensaver : public Page {
public:
  Screensaver(const std::string &uuid) : Page(page_type::screensaver, uuid) {}
  virtual ~Screensaver() {}

  void accept(PageVisitor& visitor) override;

  void set_icon_left(std::shared_ptr<StatusIconItem> left_icon);
  void set_icon_right(std::shared_ptr<StatusIconItem> right_icon);
  void set_wake_target(const std::string &target_uuid) { this->wake_target_uuid_ = target_uuid; }
  const std::string &get_wake_target() const { return this->wake_target_uuid_; }
  bool should_render_status_update(const std::string &entity_id = "") {
    // Check left/right icons (global button status icons)
    if (this->left_icon && (entity_id.empty() ||
        this->left_icon->get_entity_id() == entity_id)) {
      return true;
    }
    if (this->right_icon && (entity_id.empty() ||
        this->right_icon->get_entity_id() == entity_id)) {
      return true;
    }
    // Check all items in the screensaver (for screensaver2 entities_bottom, entities_column, etc.)
    if (!entity_id.empty()) {
      for (auto &item : this->items_) {
        auto stateful_item = page_item_cast<StatefulPageItem>(item.get());
        if (stateful_item && stateful_item->get_entity_id() == entity_id) {
          return true;
        }
      }
    }
    // If no entity_id specified, return true if we have any icons or items
    if (entity_id.empty() && !this->items_.empty()) {
      return true;
    }
    return false;
  }

  const char *get_render_instruction() const override { return "weatherUpdate"; };
  std::string &render(std::string &buffer) override;

  virtual std::string &render_status_update(std::string &buffer);

protected:
  std::shared_ptr<StatusIconItem> left_icon;
  std::shared_ptr<StatusIconItem> right_icon;
  std::string wake_target_uuid_;
};

/*
 * =============== Screensaver2 ===============
 */

// Screensaver2 section offsets in items vector
enum class screensaver_section : uint8_t {
  entities_column = 0,      // Items 0-3 (4 items)
  entities_bottom = 4,      // Items 4-9 (6 items)
  entities_under_clock = 10 // Items 10-14 (5 items)
};

class Screensaver2 : public Screensaver {
public:
  Screensaver2(const std::string &uuid) : Screensaver(uuid) {
    // Override page type and render type to screensaver2
    this->type_ = page_type::screensaver2;
    this->render_type_ = page_type::screensaver2;
  }
  virtual ~Screensaver2() {}

  void accept(PageVisitor& visitor) override;
};

} // namespace nspanel_lovelace
} // namespace esphome
