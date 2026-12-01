#ifndef GAMELOOP_H
#define GAMELOOP_H

#include <map>
#include <memory>
#include <set>
#include <string>

#include "../common_src/game_dtos.h"
#include "../common_src/queue.h"
#include "../common_src/thread.h"

#include "./game/command.h"
#include "./game/game_constants.h"
#include "./game/sectors/community_center_sector.h"
#include "./game/sectors/farm_sector.h"
#include "./game/sectors/village_sector.h"
#include "./game/world.h"
#include "persistencia/partida_guardada.h"
#include "persistencia/restaurador_partida.h"

#include "client_queues.h"

#define GAMELOOP_ERROR_TICK "Error en el tick del gameloop: "
#define GAMELOOP_ERROR_RESTORE "No se pudo restaurar al jugador "
#define GAMELOOP_ERROR_SEPARATOR ": "

class Gameloop : public Thread {
private:
  Queue<std::unique_ptr<Command>> &received_queue;
  ClientQueues &clients;
  World world;
  RestauradorPartida restaurador;
  PartidaGuardada saved_match;
  std::set<int> checked_players;

  WorldState make_world_state() const;
  void process_commands();
  void save_match();
  void restore_new_players();
  void restore_player(Player &player);
  void run_tick();

public:
  Gameloop(Queue<std::unique_ptr<Command>> &received_queue,
           ClientQueues &clients, const std::string &map_path,
           PartidaGuardada initial_save, bool resumed);

  void run() override;

  size_t cabin_count() const;
};

#endif
