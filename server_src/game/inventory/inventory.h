#ifndef INVENTORY_H_
#define INVENTORY_H_

#include <list>
#include <memory>

#include "../../world_state.h"
#include "../game_constants.h"
#include "inventory_slot.h"
#include "tool.h"

class Inventory {
private:
  std::list<InventorySlot> items;
  std::list<std::unique_ptr<Tool>> tools;
  size_t maxSlots;
  size_t maxStack;

  bool receive(InventorySlot &slot);

public:
  Inventory(size_t maxSlots, size_t maxStack)
      : items(), tools(), maxSlots(maxSlots), maxStack(maxStack) {}

  bool addItem(std::unique_ptr<Item> item);
  bool addTool(std::unique_ptr<Tool> tool);
  Tool *getTool(AvailableTools type);
  bool giveSlotTo(int index, Inventory &other);

  int countOf(const Item &sample) const;

  bool remove(const Item &sample, int amount);

  bool remove(const Item &sample, int amount, double &multipliers);

  const Item *itemAt(int index) const;
  size_t countAt(int index) const;

  bool removeFromSlot(int index);

  InventoryState state() const;
};

#endif // INVENTORY_H_
