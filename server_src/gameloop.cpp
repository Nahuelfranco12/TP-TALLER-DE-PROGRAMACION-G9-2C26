#include "gameloop.h"

#include <algorithm>
#include <chrono>
#include <exception>
#include <iostream>
#include <memory>
#include <thread>
#include <utility>

#include "editor_parser/editor_parser.h"
#include "persistencia/archivo_partida.h"
#include "persistencia/extractor_partida.h"

Gameloop::Gameloop(Queue<std::unique_ptr<Command>> &received_queue,
                   ClientQueues &clients, const std::string &map_path,
                   PartidaGuardada initial_save, bool resumed)
    : received_queue(received_queue), clients(clients),
      world(EditorParser(map_path, initial_save.codigo)()), restaurador(world),
      saved_match(std::move(initial_save)) {
  if (resumed)
    restaurador.restaurarMundo(saved_match);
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
    saved_match = ExtractorPartida(world).extraer(saved_match);
    ArchivoPartida(saved_match.codigo).escribir(saved_match);
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
  }
}

void Gameloop::restore_new_players() {
  for (const auto &[id, player] : world.getPlayers()) {
    if (!checked_players.insert(id).second)
      continue;
    try {
      restore_player(*player);
    } catch (const std::exception &e) {
      std::cerr << GAMELOOP_ERROR_RESTORE << player->getName()
                << GAMELOOP_ERROR_SEPARATOR << e.what() << '\n';
    }
  }
}

void Gameloop::restore_player(Player &player) {
  auto saved = std::ranges::find(saved_match.jugadores, player.getName(),
                                 &JugadorGuardado::nombre);
  if (saved == saved_match.jugadores.end())
    return;
  restaurador.restaurarJugador(player, *saved);
  restaurador.restaurarCama(player, saved_match.camas);
}

void Gameloop::run_tick() {
  process_commands();
  restore_new_players();
  if (world.tick())
    save_match();
  clients.send_to_all(make_world_state());
  world.clearChat();
}

void Gameloop::run() {
  const std::chrono::milliseconds tickrate(1000 / TICKS_PER_SECOND);
  auto time_1 = std::chrono::steady_clock::now();
  while (should_keep_running()) {
    try {
      run_tick();
    } catch (const ClosedQueue &) {
      return;
    } catch (const std::exception &e) {
      std::cerr << GAMELOOP_ERROR_TICK << e.what() << '\n';
    }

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
}

WorldState Gameloop::make_world_state() const { return world.state(); }

size_t Gameloop::cabin_count() const { return world.getCabinCount(); }
