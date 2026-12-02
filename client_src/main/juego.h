#ifndef MAIN_JUEGO_H
#define MAIN_JUEGO_H

#include <string>

#include <SDL2pp/SDL2pp.hh>

#include "../audio.h"
#include "../chat.h"
#include "../client.h"
#include "../interfaz.h"
#include "../inventario.h"
#include "../tasa_constante.h"
#include "../ventana_cofre.h"
#include "camara.h"
#include "common_src/game_dtos.h"
#include "controlador_mouse.h"
#include "controlador_teclado.h"
#include "dtos_pantallas.h"
#include "escena.h"
#include "jugadores.h"
#include "procesador_estado.h"

class Juego {
private:
  Client &client;

  SDL2pp::SDL sdl;
  SDL2pp::SDLImage image;
  SDL2pp::SDLTTF ttf;
  SDL2pp::Window window;
  SDL2pp::Renderer renderer;

  Jugadores jugadores;
  Escena escena;

  SectorTypeDto zona = SectorTypeDto::FARM;
  Camara camara;

  Audio audio;
  Interfaz interfaz;
  Inventario inventario;
  Chat chat;
  VentanaCofre ventana_cofre;

  TasaConstante tasa;
  long vueltas;

  const SDL2pp::Color fondo;

  SectorStateDto ultimo_estado;
  ProcesadorEstado procesador;
  ControladorMouse mouse;
  ControladorTeclado teclado;

  bool procesar_eventos();

  void dibujar();

public:
  Juego(Client &client, const DatosPersonaje &elegido,
        const std::string &codigo_partida);

  bool ejecutar();

  void ocultar_ventana();
};

#endif
