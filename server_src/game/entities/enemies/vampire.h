#ifndef VAMPIRE_H_
#define VAMPIRE_H_

#include "../../game_constants.h"
#include "enemy.h"

class Vampire : public Enemy {
private:
  Vampire *partner;
  int reviveCountdown;

  bool inFrenzy() const;

public:
  Vampire(Position position, EnemyType kind, const EnemyStats& vampireStats);

  void setPartner(Vampire *otherVampire);
  Vampire *getPartner() const { return partner; }

  bool removeOnDeath() const override;
  int getDamage() const override;
  int getTicksPerMove() const override;

  void tick() override;
  Decision decide(const Sector &sector) override;
};

#endif
