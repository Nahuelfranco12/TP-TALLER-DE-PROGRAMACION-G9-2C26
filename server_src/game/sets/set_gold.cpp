#include "set_gold.h"

#include "server_src/game/game_constants.h"

#include <stdexcept>

SetGold::SetGold() : goals({{MoneyType::GOLD, {SET_MONEY_COUNT_GOLD, 0}}}) {}

void SetGold::cheatComplete() {
  for (auto &[goalType, goal] : goals) {
    goal.current = goal.target;
  }
  completed = true;
}

bool SetGold::checkComplete() {
  for (const auto &[goalType, goal] : goals) {
    if (goal.current < goal.target)
      return false;
  }
  return true;
}

bool SetGold::complete(GoalTypes goal, size_t count) {
  (void)goal;
  if (completed)
    return true;

  MoneyType goalType;
  try {
    goalType = std::get<MoneyType>(goal);
  } catch (const std::bad_variant_access &) {
    return false;
  }

  auto it = goals.find(MoneyType::GOLD);
  if (it == goals.end())
    return false;

  GoalProgress &progress = it->second;
  progress.current += count;
  if (progress.current > progress.target)
    progress.current = progress.target;

  if (checkComplete()) {
    completed = true;
    return true;
  }
  return false;
}

SetState SetGold::state() const {
  SetState result;
  result.type = static_cast<int>(SetType::MONEY);
  result.completed = completed;
  for (const auto &[goalType, goal] : goals) {
    result.goals.push_back(
        {static_cast<int>(goalType), goal.current, goal.target});
  }
  return result;
}
