#pragma once

#include "card_base.h"
#include "entity.h"
#include "page_item_visitor.h"
#include "esphome/core/optional.h"
#include <memory>
#include <stdint.h>
#include <string>

namespace esphome {
namespace nspanel_lovelace {

/*
 * =============== GridCardEntityItem ===============
 */

class GridCardEntityItem : public CardItem {
public:
  GridCardEntityItem(const std::string &uuid, std::shared_ptr<Entity> entity);
  GridCardEntityItem(
      const std::string &uuid, std::shared_ptr<Entity> entity, 
      const std::string &display_name);
  // virtual ~GridCardEntityItem() {}

  void accept(PageItemVisitor& visitor) override;
};

/*
 * =============== EntitiesCardEntityItem ===============
 */

class EntitiesCardEntityItem :
    public CardItem,
    public PageItem_Value {
public:
  EntitiesCardEntityItem(const std::string &uuid, std::shared_ptr<Entity> entity);
  EntitiesCardEntityItem(
      const std::string &uuid, std::shared_ptr<Entity> entity,
      const std::string &display_name);
  // virtual ~EntitiesCardEntityItem() {}

  void accept(PageItemVisitor& visitor) override;

  void on_entity_attribute_change(ha_attr_type attr, const std::string &value) override;

  const std::string &get_value() const { return this->value_; }

protected:
  static void state_generic_fn(StatefulPageItem *me);
  static void state_on_off_fn(StatefulPageItem *me);
  static void state_button_fn(StatefulPageItem *me);
  static void state_scene_fn(StatefulPageItem *me);
  static void state_script_fn(StatefulPageItem *me);
  static void state_timer_fn(StatefulPageItem *me);
  static void state_cover_fn(StatefulPageItem *me);
  static void state_climate_fn(StatefulPageItem *me);
  static void state_number_fn(StatefulPageItem *me);
  static void state_lock_fn(StatefulPageItem *me);
  static void state_weather_fn(StatefulPageItem *me);
  static void state_sun_fn(StatefulPageItem *me);
  static void state_vacuum_fn(StatefulPageItem *me);
  static void state_translate_fn(StatefulPageItem *me);

  void set_on_state_callback_(const char *type) override;

  // output: type~internalName~icon~iconColor~displayName~value
  std::string &render_(std::string &buffer) override;
  uint16_t get_render_buffer_reserve_() const override;
};

/*
 * =============== PowerItem ===============
 */

class PowerItem :
    public CardItem,
    public PageItem_Value {
public:
  PowerItem(const std::string &uuid, std::shared_ptr<Entity> entity);
  PowerItem(
      const std::string &uuid, std::shared_ptr<Entity> entity,
      const std::string &display_name);
  PowerItem(
      const std::string &uuid, std::shared_ptr<Entity> entity,
      const std::string &display_name, int16_t speed);
  // virtual ~PowerItem() {}

  void accept(PageItemVisitor& visitor) override;

  void on_entity_type_change(const char *type) override;
  void on_entity_attribute_change(ha_attr_type attr, const std::string &value) override;

  int16_t get_speed() const { return this->speed_; }
  void set_speed(int16_t speed);
  void set_speed_lambda(std::function<int16_t()> &&f);

  const std::string &get_value() const { return this->value_; }

protected:
  int16_t speed_;
  std::function<int16_t()> speed_lambda_;
  bool has_speed_lambda_;

  static void state_power_fn(StatefulPageItem *me);

  void set_on_state_callback_(const char *type) override;

  // output: type~internalName~icon~iconColor~displayName~value~speed
  std::string &render_(std::string &buffer) override;
  uint16_t get_render_buffer_reserve_() const override;
};

} // namespace nspanel_lovelace
} // namespace esphome