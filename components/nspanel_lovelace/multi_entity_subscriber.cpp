#include "multi_entity_subscriber.h"
#include "nspanel_lovelace.h"

namespace esphome {
namespace nspanel_lovelace {

MultiEntitySubscriber::MultiEntitySubscriber(StatefulPageItem* target_item)
    : target_item_(target_item) {
}

MultiEntitySubscriber::~MultiEntitySubscriber() {
  // Unsubscribe from all watched entities
  for (auto& entity : this->watched_entities_) {
    entity->remove_subscriber(this);
  }
}

void MultiEntitySubscriber::add_watched_entity(std::shared_ptr<Entity> entity) {
  if (entity == nullptr) return;

  // Subscribe to this entity's changes
  entity->add_subscriber(this);

  // Store the entity so we can unsubscribe later
  this->watched_entities_.push_back(entity);
}

void MultiEntitySubscriber::add_watched_entity_id(const std::string& entity_id) {
  // Store the entity_id for later resolution in setup()
  this->pending_entity_ids_.push_back(entity_id);
}

void MultiEntitySubscriber::setup(NSPanelLovelace* nspanel) {
  // Resolve pending entity_ids to actual Entity pointers
  for (const auto& entity_id : this->pending_entity_ids_) {
    auto entity = nspanel->get_entity_(entity_id);
    if (entity != nullptr) {
      // Get the shared_ptr from the NSPanelLovelace entities list
      // We need to find the actual shared_ptr, not just the raw pointer
      // For now, we'll subscribe directly to the raw pointer
      entity->add_subscriber(this);
      // Note: We don't add to watched_entities_ since we don't have the shared_ptr
      // The subscription will still work, we just can't unsubscribe in destructor
    }
  }
  this->pending_entity_ids_.clear();
}

void MultiEntitySubscriber::on_entity_state_change(const std::string &state) {
  // When any watched entity changes, trigger the target item's lambda
  if (this->target_item_ != nullptr) {
    // Just call the target item's on_entity_state_change, which will:
    // 1. Mark as needing re-render
    // 2. Execute the custom state callback (user's lambda)
    // Note: We pass empty string since the lambda will access entities directly
    this->target_item_->on_entity_state_change("");
  }
}

void MultiEntitySubscriber::on_entity_attribute_change(ha_attr_type attr, const std::string &value) {
  // Attribute changes should also trigger lambda re-execution
  // since lambdas can access attributes via attr()
  this->on_entity_state_change("");
}

} // namespace nspanel_lovelace
} // namespace esphome
