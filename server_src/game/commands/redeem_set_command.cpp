#include "redeem_set_command.h"

#include "../entities/player.h"
#include "../game_constants.h"
#include "../inventory/crop_item.h"
#include "../inventory/inventory.h"
#include "../sets/set.h"
#include "../world.h"

#include <algorithm>

void RedeemSetCommand::execute(World &world) {
  Player *player = world.getPlayer(this->playerId);
  if (!player)
    return;

  SetType setType = static_cast<SetType>(this->setIndex);
  if (setType != SetType::MONEY && this->amount <= 0)
    return;

  if (setType == SetType::FIGHT)
    return; // se completa a medida que matas enemigos

  const auto &sets = world.getSets();
  const auto it =
      std::find_if(sets.begin(), sets.end(),
                   [setType](const auto &s) { return s->type() == setType; });
  const Set *targetSet = it == sets.end() ? nullptr : it->get();
  if (!targetSet || targetSet->isComplete())
    return;

  Inventory &inventory = player->getInventory();

  if (setType == SetType::MONEY) {
    // Como mucho se dona lo que falta para la meta
    const SetState setState = targetSet->state();
    int missing = 0;
    for (const SetGoalState &goal : setState.goals)
      missing += static_cast<int>(goal.target - goal.current);
    int redeemAmount = this->amount;
    if (redeemAmount <= 0 || redeemAmount > missing)
      redeemAmount = missing;
    if (redeemAmount > static_cast<int>(player->getCoins()))
      redeemAmount = static_cast<int>(player->getCoins());
    if (redeemAmount <= 0)
      return;
    player->spendCoins(redeemAmount);
    world.recordProgress(GoalTypes(MoneyType::GOLD), redeemAmount);
    return;
  }

  if (this->slotIndex < 0 ||
      static_cast<size_t>(this->slotIndex) >= inventory.state().items.size())
    return;

  const Item *item = inventory.itemAt(this->slotIndex);
  if (!item ||
      inventory.countAt(this->slotIndex) < static_cast<size_t>(this->amount))
    return;

  GoalTypes goal = GoalTypes(MineralTypes::GOLD);
  bool valid = false;

  switch (setType) {
  case SetType::CROP: {
    if (item->getType() != ItemType::CROP)
      return;
    const CropItem *cropItem = dynamic_cast<const CropItem *>(item);
    if (!cropItem)
      return;
    CropQuality quality = cropItem->getQuality();
    if (quality != CropQuality::INCREDIBLE && quality != CropQuality::PERFECT)
      return;
    goal = GoalTypes(static_cast<CropTypes>(item->subtypeToInt()));
    valid = true;
    break;
  }
  case SetType::METAL: {
    if (item->getType() != ItemType::MINERAL)
      return;
    goal = GoalTypes(static_cast<MineralTypes>(item->subtypeToInt()));
    valid = true;
    break;
  }
  case SetType::ANIMAL: {
    if (item->getType() != ItemType::ANIMAL_PRODUCT)
      return;
    goal = GoalTypes(static_cast<AnimalType>(item->subtypeToInt()));
    valid = true;
    break;
  }
  default:
    return;
  }

  if (!valid)
    return;

  for (int i = 0; i < this->amount; ++i) {
    if (!inventory.removeFromSlot(this->slotIndex))
      return;
  }

  world.recordProgress(goal, this->amount);
}
