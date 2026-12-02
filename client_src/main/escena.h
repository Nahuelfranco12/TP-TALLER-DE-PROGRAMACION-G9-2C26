#ifndef MAIN_ESCENA_H
#define MAIN_ESCENA_H

#include <SDL2pp/SDL2pp.hh>

#include "../alrededores.h"
#include "../caverna.h"
#include "../centro_comunitario.h"
#include "../decoraciones.h"
#include "../granja.h"
#include "../mapa_mundo.h"
#include "../pueblo.h"
#include "camara.h"
#include "common_src/game_dtos.h"
#include "mapas.h"

// Todo lo que se dibuja de cada zona: suelo, edificios, entidades y fondo
class Escena {
private:
  struct Sectores {
    SectorStateDto granja;
    SectorStateDto caverna;
    SectorStateDto pueblo;
    SectorStateDto centro;
  };

  static Sectores separar(const WorldMapDto &mundo);

  Sectores iniciales;
  Mapas mapas;
  Alrededores alrededores;
  Granja granja;
  Granja muebles_cabana;
  Caverna caverna;
  Pueblo pueblo;
  Decoraciones decoraciones;
  CentroComunitario centro;
  MapaMundo mapa_mundo;

  void dibujar_granja_de_fondo(SDL2pp::Renderer &renderer,
                               const SDL2pp::Window &window,
                               const Camara &camara);

public:
  Escena(SDL2pp::Renderer &renderer, const WorldMapDto &mundo);

  void actualizar(SectorTypeDto zona, const SectorStateDto &estado);

  void animar(long vueltas);

  // El orden importa: en la cabaña primero va la granja oscurecida
  void dibujar(SDL2pp::Renderer &renderer, const SDL2pp::Window &window,
               SectorTypeDto zona, const Camara &camara);

  Caverna &obtener_caverna();
  Pueblo &obtener_pueblo();
  CentroComunitario &obtener_centro();
  MapaMundo &obtener_mapa_mundo();

  bool hay_cama_en_la_cabana(int tile_x, int tile_y) const;
};

#endif
