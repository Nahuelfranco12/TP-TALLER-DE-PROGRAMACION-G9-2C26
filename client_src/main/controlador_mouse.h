#ifndef MAIN_CONTROLADOR_MOUSE_H
#define MAIN_CONTROLADOR_MOUSE_H

#include <SDL2pp/SDL2pp.hh>

#include "../audio.h"
#include "../client.h"
#include "../interfaz.h"
#include "../inventario.h"
#include "../personaje.h"
#include "../ventana_cofre.h"
#include "camara.h"
#include "common_src/game_dtos.h"
#include "escena.h"

// Clic izquierdo: decide a quién le toca según lo que esté abierto
class ControladorMouse {
private:
  Client &client;
  const SDL2pp::Window &window;
  Camara &camara;
  Personaje &personaje;
  Escena &escena;
  Interfaz &interfaz;
  Inventario &inventario;
  VentanaCofre &ventana_cofre;
  Audio &audio;
  const SectorTypeDto &zona;
  const SectorStateDto &ultimo_estado;

  void click_tienda(int mouse_x, int mouse_y);
  void click_centro(int mouse_x, int mouse_y);
  // Fuera de toda ventana: inventario o regalo a otro jugador
  void click_mundo(int mouse_x, int mouse_y);
  void ofrecer_regalo(int mouse_x, int mouse_y, int casillero);

public:
  ControladorMouse(Client &client, const SDL2pp::Window &window, Camara &camara,
                   Personaje &personaje, Escena &escena, Interfaz &interfaz,
                   Inventario &inventario, VentanaCofre &ventana_cofre,
                   Audio &audio, const SectorTypeDto &zona,
                   const SectorStateDto &ultimo_estado);

  void click(int mouse_x, int mouse_y);
};

#endif
