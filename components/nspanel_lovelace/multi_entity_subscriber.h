#pragma once

#include <functional>
#include <memory>
#include <vector>
#include "entity.h"
#include "page_item_base.h"

namespace esphome {
namespace nspanel_lovelace {

/**
 * MultiEntitySubscriber allows a StatefulPageItem to react to changes
 * in multiple entities, not just its primary entity.
 *
 * This enables lambdas to access and react to changes from dependent entities.
 */
class MultiEntitySubscriber : public IEntitySubscriber {
public:
  MultiEntitySubscriber(StatefulPageItem* target_item);
  ~MultiEntitySubscriber() override;

  /**
   * Add an entity to watch by its shared_ptr. When any watched entity changes,
   * the target item's lambda will be re-executed.
   */
  void add_watched_entity(std::shared_ptr<Entity> entity);

  /**
   * Add an entity to watch by entity_id. The entity will be looked up from
   * the NSPanelLovelace instance at setup time.
   */
  void add_watched_entity_id(const std::string& entity_id);

  /**
   * Called by NSPanelLovelace after all entities are created.
   * This resolves entity_ids to actual Entity pointers.
   */
  void setup(class NSPanelLovelace* nspanel);

  /**
   * Called when any watched entity's state changes.
   * This triggers the target item's lambda to re-execute.
   */
  void on_entity_state_change(const std::string &state) override;
  void on_entity_attribute_change(ha_attr_type attr, const std::string &value) override;

private:
  StatefulPageItem* target_item_;
  std::vector<std::shared_ptr<Entity>> watched_entities_;
  std::vector<std::string> pending_entity_ids_;
};

} // namespace nspanel_lovelace
} // namespace esphome
