#include "match.h"

#include <memory>
#include <utility>

#include "../common_src/constants.h"
#include "game/game_constants.h"

Match::Match(const std::string &map_path, PartidaGuardada initial_save,
             bool resumed)
    : name(initial_save.nombre), code(initial_save.codigo),
      received_queue(QUEUE_MAX_SIZE),
      gameloop(received_queue, clients, map_path, std::move(initial_save),
               resumed),
      max_players(gameloop.cabin_count()) {
  gameloop.start();
}

bool Match::join(int client_id, Queue<WorldState> &to_send_queue) {
  if (static_cast<size_t>(clients.size()) >= max_players)
    return false;
  clients.add_client(client_id, to_send_queue);
  return true;
}

void Match::leave(int client_id) {
  clients.remove_client(client_id);
  try {
    received_queue.push(std::make_unique<LeaveCommand>(client_id));
  } catch (const ClosedQueue &) {
  }
}

void Match::push_command(std::unique_ptr<Command> cmd) {
  received_queue.push(std::move(cmd));
}

const std::string &Match::get_name() const { return name; }

int Match::player_count() { return clients.size(); }

Match::~Match() {
  try {
    received_queue.close();
  } catch (const std::exception &) {
  }

  try {
    gameloop.stop();
    gameloop.join();
  } catch (const std::exception &) {
  }
}
