#include "mapas.h"

#include "../constantes_sdl.h"
#include "constantes_main.h"

Mapas::Mapas(SDL2pp::Renderer &renderer, const SectorStateDto &sector_granja,
             const SectorStateDto &sector_caverna,
             const SectorStateDto &sector_pueblo,
             const SectorStateDto &sector_centro)
    : granja(renderer, sector_granja.type, sector_granja.width,
             sector_granja.height, SEMILLA_GRANJA),
      caverna(renderer, sector_caverna.type, sector_caverna.width,
              sector_caverna.height, SEMILLA_CAVERNA),
      pueblo(renderer, sector_pueblo.type, sector_pueblo.width,
             sector_pueblo.height, SEMILLA_PUEBLO),
      centro(renderer, sector_centro.type, sector_centro.width,
             sector_centro.height, SEMILLA_PUEBLO),
      cabana(renderer, SectorTypeDto::CABIN, CABANA_ANCHO, CABANA_ALTO,
             SEMILLA_CABANA) {
  granja.actualizar(sector_granja.sector);
  caverna.actualizar(sector_caverna.sector);
  pueblo.actualizar(sector_pueblo.sector);
  centro.actualizar(sector_centro.sector);
}

Mapa &Mapas::de_granja() { return granja; }

Mapa &Mapas::de_caverna() { return caverna; }

Mapa &Mapas::de_pueblo() { return pueblo; }

Mapa &Mapas::de_centro() { return centro; }

Mapa &Mapas::de_cabana() { return cabana; }

Mapa &Mapas::de(SectorTypeDto zona) {
  Mapa *mapa_actual = &granja;
  if (zona == SectorTypeDto::CAVERN) {
    mapa_actual = &caverna;
  } else if (zona == SectorTypeDto::VILLAGE) {
    mapa_actual = &pueblo;
  } else if (zona == SectorTypeDto::COMMUNITY_CENTER) {
    mapa_actual = &centro;
  } else if (zona == SectorTypeDto::CABIN) {
    mapa_actual = &cabana;
  }
  return *mapa_actual;
}
