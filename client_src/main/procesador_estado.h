#ifndef MAIN_PROCESADOR_ESTADO_H
#define MAIN_PROCESADOR_ESTADO_H

#include <SDL2pp/SDL2pp.hh>

#include "../audio.h"
#include "../chat.h"
#include "../client.h"
#include "../interfaz.h"
#include "../inventario.h"
#include "../ventana_cofre.h"
#include "common_src/game_dtos.h"
#include "escena.h"
#include "jugadores.h"

// Aplica a la pantalla el último estado que mandó el server
class ProcesadorEstado {
private:
  Client &client;
  SDL2pp::Renderer &renderer;
  Escena &escena;
  Jugadores &jugadores;
  Audio &audio;
  Interfaz &interfaz;
  Inventario &inventario;
  Chat &chat;
  VentanaCofre &ventana_cofre;
  SectorTypeDto &zona;
  SectorStateDto &ultimo_estado;

  // Cierra lo abierto y cambia la música
  void cambiar_zona(SectorTypeDto nueva);

  void actualizar_jugadores(const SectorStateDto &estado);
  void actualizar_propio(const PlayerDto &jugador, int x, int y);
  void actualizar_otro(const PlayerDto &jugador, int x, int y);

public:
  ProcesadorEstado(Client &client, SDL2pp::Renderer &renderer, Escena &escena,
                   Jugadores &jugadores, Audio &audio, Interfaz &interfaz,
                   Inventario &inventario, Chat &chat,
                   VentanaCofre &ventana_cofre, SectorTypeDto &zona,
                   SectorStateDto &ultimo_estado);

  // true si el server avisó que terminó la partida
  bool procesar();
};

#endif
