#ifndef SKELETON_H_
#define SKELETON_H_

#include "enemy.h"

class Skeleton : public Enemy {
private:
  int ticksDead;

public:
  Skeleton(Position position, EnemyStats skeletonStats)
      : Enemy(EnemyType::SKELETON, position, skeletonStats),
        ticksDead(0) {}

  bool removeOnDeath() const override { return false; }

  void tick() override {
    Enemy::tick();
    if (!isDead())
      return;
    ticksDead++;
    if (ticksDead >= SKELETON_REVIVE_TICKS) {
      restoreHits(SKELETON_LIFE);
      ticksDead = 0;
    }
  }

};

#endif // SKELETON_H_
