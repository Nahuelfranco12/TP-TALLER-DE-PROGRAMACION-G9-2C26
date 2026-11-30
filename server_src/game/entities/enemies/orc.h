#ifndef ORC_H_
#define ORC_H_

#include "../../inventory/mineral_item.h"
#include "enemy.h"

#include <cstdlib>
#include <memory>

class Orc : public Enemy {
private:
  int groupId = -1;

public:
  Orc(Position position, const EnemyStats &orcStats)
      : Enemy(EnemyType::ORC, position, orcStats) {}

  std::unique_ptr<Item> dropItem() const override {
    if (std::rand() % 100 >= ORC_SILVER_DROP_PERCENT)
      return nullptr;
    return std::make_unique<MineralItem>(PRICE_IRON, MineralTypes::IRON);
  }

  bool removeOnDeath() const override { return true; }

  int getGroupId() const { return groupId; }
  void setGroupId(int id) { groupId = id; }

  void tick() override {
    Enemy::tick();
    if (!isDead())
      return;
  }
};

#endif // ORC_H_
