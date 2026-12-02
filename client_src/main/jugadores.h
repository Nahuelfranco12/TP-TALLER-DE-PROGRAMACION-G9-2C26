#ifndef MAIN_JUGADORES_H
#define MAIN_JUGADORES_H

#include <map>
#include <memory>
#include <set>

#include <SDL2pp/SDL2pp.hh>

#include "../personaje.h"
#include "common_src/game_dtos.h"
#include "dtos_pantallas.h"

// El granjero propio y los demás jugadores de la partida, por id
class Jugadores {
private:
  Personaje personaje;
  std::map<size_t, std::unique_ptr<Personaje>> otros;

public:
  Jugadores(SDL2pp::Renderer &renderer, const DatosPersonaje &elegido);

  Personaje &propio();

  // Si es la primera vez que viene, lo crea con su ropa
  Personaje &otro(SDL2pp::Renderer &renderer, const PlayerDto &jugador,
                  bool &recien_llegado);

  // Los que ya no vienen en el estado se fueron de la partida
  void quitar_ausentes(const std::set<size_t> &presentes);

  void animar(long vueltas);

  // Primero los demás, el propio queda encima
  void dibujar(SDL2pp::Renderer &renderer, int camara_x, int camara_y);
};

#endif
