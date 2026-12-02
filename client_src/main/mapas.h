#ifndef MAIN_MAPAS_H
#define MAIN_MAPAS_H

#include <SDL2pp/SDL2pp.hh>

#include "../mapa.h"
#include "common_src/game_dtos.h"

// El suelo de cada zona. Se construyen y actualizan juntos porque
// Alrededores y MapaMundo leen su tamaño ya actualizado
class Mapas {
private:
  Mapa granja;
  Mapa caverna;
  Mapa pueblo;
  Mapa centro;
  Mapa cabana;

public:
  Mapas(SDL2pp::Renderer &renderer, const SectorStateDto &sector_granja,
        const SectorStateDto &sector_caverna,
        const SectorStateDto &sector_pueblo,
        const SectorStateDto &sector_centro);

  Mapa &de_granja();
  Mapa &de_caverna();
  Mapa &de_pueblo();
  Mapa &de_centro();
  Mapa &de_cabana();

  Mapa &de(SectorTypeDto zona);
};

#endif
