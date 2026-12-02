#ifndef MAIN_JUGADORES_H
#define MAIN_JUGADORES_H

#include <map>
#include <memory>
#include <set>

#include <SDL2pp/SDL2pp.hh>

#include "../personaje.h"
#include "common_src/game_dtos.h"
#include "dtos_pantallas.h"

class Jugadores {
private:
  Personaje personaje;
  std::map<size_t, std::unique_ptr<Personaje>> otros;

public:
  Jugadores(SDL2pp::Renderer &renderer, const DatosPersonaje &elegido);

  Personaje &propio();

  Personaje &otro(SDL2pp::Renderer &renderer, const PlayerDto &jugador,
                  bool &recien_llegado);

  void quitar_ausentes(const std::set<size_t> &presentes);

  void animar(long vueltas);

  void dibujar(SDL2pp::Renderer &renderer, int camara_x, int camara_y);
};

#endif
