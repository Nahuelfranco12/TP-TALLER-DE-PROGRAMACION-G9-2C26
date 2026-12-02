#ifndef MAIN_CONTROLADOR_TECLADO_H
#define MAIN_CONTROLADOR_TECLADO_H

#include <SDL.h>

#include "../client.h"
#include "../interfaz.h"
#include "../inventario.h"
#include "../personaje.h"
#include "common_src/game_dtos.h"
#include "conversiones.h"
#include "escena.h"

class ControladorTeclado {
private:
  Client &client;
  Personaje &personaje;
  Escena &escena;
  Inventario &inventario;
  Interfaz &interfaz;
  const SectorTypeDto &zona;
  bool viendo_mapa = false;

  static bool es_tecla(const SDL_Event &evento, SDL_Keycode tecla);
  static bool es_tecla_sin_repetir(const SDL_Event &evento, SDL_Keycode tecla);

  void seleccionar_casillero(SDL_Keycode tecla);
  void manejar_cheats(const SDL_Event &evento, DirectionDto direccion);
  void accion(const Frente &frente);

public:
  ControladorTeclado(Client &client, Personaje &personaje, Escena &escena,
                     Inventario &inventario, Interfaz &interfaz,
                     const SectorTypeDto &zona);

  bool manejar(const SDL_Event &evento);

  void mover();

  bool mapa_abierto() const;
};

#endif
