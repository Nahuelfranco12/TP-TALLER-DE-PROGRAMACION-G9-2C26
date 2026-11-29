#include "gameloop.h"

#include <chrono>
#include <exception>
#include <memory>
#include <thread>
#include <utility>
#include <iostream>

#include "editor_parser/editor_parser.h"
#include "persistencia/adaptador_partida.h"
#include "persistencia/archivo_partida.h"

Gameloop::Gameloop(Queue<std::unique_ptr<Command>> &received_queue,
                   ClientQueues &clients, const std::string &map_path,
                   PartidaGuardada initial_save, bool resumed)
    : received_queue(received_queue), clients(clients),
      world(EditorParser(map_path, initial_save.codigo)()),
      saved_match(std::move(initial_save)) {
  if (resumed)
    restaurarPartida(world, saved_match);
}

void Gameloop::process_commands() {
  std::unique_ptr<Command> cmd;
  while (received_queue.try_pop(cmd)) {
    try {
      cmd->execute(this->world);
    } catch (const std::exception &e) {
      std::cerr << "Error ejecutando un comando " << e.what() << std::endl;
    }
  }
}

void Gameloop::save_match() {
  try {
    saved_match = extraerPartida(world, saved_match);
    escribirPartida(saved_match, carpetaDePartida(saved_match.codigo));
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
  }
}

void Gameloop::restore_new_players() {
  for (const auto &[id, player] : world.getPlayers()) {
    if (!checked_players.insert(id).second)
      continue;
    for (const JugadorGuardado &saved : saved_match.jugadores) {
      if (saved.nombre == player->getName()) {
        restaurarJugador(*player, saved);
        restaurarCama(world, *player, saved_match);
        break;
      }
    }
  }
}

void Gameloop::setupFarm() {
  auto farm = std::make_unique<FarmSector>(SECTOR_DIMENSION_1, SECTOR_DIMENSION_2);
  this->world.addSector(std::move(farm));
}

void Gameloop::setupVillage() {
  //TODO : SACAR POSICIONES HARDCODEADAS
  this->world.addSector(
    std::make_unique<VillageSector>(SECTOR_DIMENSION_2, SECTOR_DIMENSION_1));

  this->world.spawnMerchant(IdSector::VILLAGE,
                            Position(0, 0),
                            MerchantType::PIERRE);
  this->world.spawnMerchant(IdSector::VILLAGE,
                            Position(7, 0),
                            MerchantType::CLINT);
  this->world.spawnMerchant(IdSector::VILLAGE,
                            Position(0, 7),
                            MerchantType::ROBIN);
  this->world.spawnMerchant(IdSector::VILLAGE,
                            Position(7, 7),
                            MerchantType::MARNIE);
}

void Gameloop::addWorldSectors() {
  setupFarm();
  setupVillage();

  world.addDoor(IdSector::FARM, IdSector::VILLAGE, Position(0, 15),
                Position(0, 15));

  this->world.addSector(
      std::make_unique<CommunityCenterSector>(COMMUNITY_CENTER_WIDTH, COMMUNITY_CENTER_HEIGHT));

  world.addDoor(IdSector::VILLAGE, IdSector::COMMUNITY_CENTER, Position(14, 40),
                Position(10, 11));

  // TODO: los animales los coloca el jugador, del inventario
  this->world.spawnAnimal(IdSector::FARM, Position(10, 10), AnimalType::COW);
  this->world.spawnAnimal(IdSector::FARM, Position(11, 10),
                          AnimalType::CHICKEN);
  this->world.spawnAnimal(IdSector::FARM, Position(10, 11), AnimalType::COW);
  this->world.spawnAnimal(IdSector::FARM, Position(11, 11),
                          AnimalType::CHICKEN);

  //Cavern::setup(this->world);
}

void Gameloop::run() {
  const std::chrono::milliseconds tickrate(1000 / TICKS_PER_SECOND);
  auto time_1 = std::chrono::steady_clock::now();
    //save_match();
  try {
    while (should_keep_running()) {
      process_commands();
      restore_new_players();
      if (world.tick())
        save_match();
      clients.send_to_all(make_world_state());
      world.clearChat();

      auto time_2 = std::chrono::steady_clock::now();
      auto rest = tickrate - (time_2 - time_1);

      if (rest < std::chrono::nanoseconds(0)) {
        auto behind = -rest;
        rest = tickrate - behind % tickrate;
        time_1 += behind + rest;
      }

      std::this_thread::sleep_for(rest);
      time_1 += tickrate;
    }
  } catch (const ClosedQueue &) {
  }
}

WorldState Gameloop::make_world_state() const { return world.state(); }

size_t Gameloop::cabin_count() const { return world.getCabinCount(); }