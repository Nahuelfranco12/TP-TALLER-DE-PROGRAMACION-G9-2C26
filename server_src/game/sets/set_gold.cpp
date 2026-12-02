#include "set_gold.h"

#include "server_src/game/game_constants.h"

#include <variant>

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
  if (completed)
    return true;

  if (!std::holds_alternative<MoneyType>(goal))
    return false;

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
