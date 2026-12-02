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

// Teclas sueltas (salir, mapa, casilleros, regalo, cheats, acción) y
// movimiento continuo con las flechas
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
  // Ignora la repetición de la tecla mantenida
  static bool es_tecla_sin_repetir(const SDL_Event &evento, SDL_Keycode tecla);

  void seleccionar_casillero(SDL_Keycode tecla);
  void manejar_cheats(const SDL_Event &evento, DirectionDto direccion);
  // Usa lo que tiene en la mano sobre el tile de adelante
  void accion(const Frente &frente);

public:
  ControladorTeclado(Client &client, Personaje &personaje, Escena &escena,
                     Inventario &inventario, Interfaz &interfaz,
                     const SectorTypeDto &zona);

  // false si pidió salir del juego
  bool manejar(const SDL_Event &evento);

  void mover();

  bool mapa_abierto() const;
};

#endif
