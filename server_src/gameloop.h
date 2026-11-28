#ifndef GAMELOOP_H
#define GAMELOOP_H

#include <map>
#include <memory>
#include <string>

#include "../common_src/game_dtos.h"
#include "../common_src/queue.h"
#include "../common_src/thread.h"

#include "./game/command.h"
#include "./game/game_constants.h"
//#include "./game/sectors/cavern.h"
#include "./game/sectors/farm_sector.h"
#include "./game/sectors/village_sector.h"
#include "./game/sectors/community_center_sector.h"
#include "./game/world.h"
#include "persistencia/partida_guardada.h"

#include "client_queues.h"

class Gameloop : public Thread {
private:
  Queue<std::unique_ptr<Command>> &received_queue;
  ClientQueues &clients;
  World world;
  PartidaGuardada saved_match;

  WorldState make_world_state() const;
  void process_commands();
  void setupVillage();
  void setupFarm();
  void addWorldSectors();
  void save_match();

public:
	Gameloop(Queue<std::unique_ptr<Command>> &received_queue,
           ClientQueues &clients, const std::string &map_path,
           PartidaGuardada initial_save);

  void run() override;
};

#endif
