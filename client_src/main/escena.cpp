#include "escena.h"

#include "../constantes_sdl.h"

Escena::Sectores Escena::separar(const WorldMapDto &mundo) {
  Sectores sectores;
  for (const SectorStateDto &sector : mundo.sectors) {
    if (sector.type == SectorTypeDto::FARM)
      sectores.granja = sector;
    if (sector.type == SectorTypeDto::CAVERN)
      sectores.caverna = sector;
    if (sector.type == SectorTypeDto::VILLAGE)
      sectores.pueblo = sector;
    if (sector.type == SectorTypeDto::COMMUNITY_CENTER)
      sectores.centro = sector;
  }
  return sectores;
}

Escena::Escena(SDL2pp::Renderer &renderer, const WorldMapDto &mundo)
    : iniciales(separar(mundo)),
      mapas(renderer, iniciales.granja, iniciales.caverna, iniciales.pueblo,
            iniciales.centro),
      alrededores(renderer, mapas.de_granja().obtener_ancho(),
                  mapas.de_granja().obtener_alto(), SEMILLA_ALREDEDORES),
      granja(renderer), muebles_cabana(renderer), caverna(renderer),
      pueblo(renderer), decoraciones(renderer), centro(renderer),
      mapa_mundo(renderer, mundo, mapas.de_granja(), mapas.de_pueblo(),
                 mapas.de_caverna(), granja, pueblo, caverna) {
  granja.actualizar_edificios(iniciales.granja.buildings);
  pueblo.actualizar_edificios(iniciales.pueblo.buildings);
}

void Escena::actualizar(SectorTypeDto zona, const SectorStateDto &estado) {
  if (zona == SectorTypeDto::CAVERN) {
    mapas.de_caverna().actualizar(estado.sector);
    caverna.actualizar(estado.entities);
  } else if (zona == SectorTypeDto::VILLAGE) {
    mapas.de_pueblo().actualizar(estado.sector);
    pueblo.actualizar(estado.entities);
    pueblo.actualizar_edificios(estado.buildings);
  } else if (zona == SectorTypeDto::COMMUNITY_CENTER) {
    mapas.de_centro().actualizar(estado.sector);
  } else if (zona == SectorTypeDto::CABIN) {
    mapas.de_cabana().actualizar(estado.sector);
    muebles_cabana.actualizar(estado.entities);
  } else {
    mapas.de_granja().actualizar(estado.sector);
    granja.actualizar(estado.entities);
    granja.actualizar_edificios(estado.buildings);
  }
}

void Escena::animar(long vueltas) {
  granja.animar(vueltas);
  muebles_cabana.animar(vueltas);
  caverna.animar(vueltas);
  pueblo.animar(vueltas);
}

void Escena::dibujar_granja_de_fondo(SDL2pp::Renderer &renderer,
                                     const SDL2pp::Window &window,
                                     const Camara &camara) {
  mapas.de_granja().dibujar(renderer, camara.obtener_granja_x(),
                            camara.obtener_granja_y(), window.GetWidth(),
                            window.GetHeight());
  granja.dibujar(renderer, camara.obtener_granja_x(),
                 camara.obtener_granja_y());
  alrededores.dibujar(renderer, camara.obtener_granja_x(),
                      camara.obtener_granja_y(), window.GetWidth(),
                      window.GetHeight());

  const SDL2pp::Color oscurecer = COLOR_CABANA_OSCURECER;
  renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
  renderer.SetDrawColor(oscurecer);
  renderer.FillRect(SDL2pp::Rect(0, 0, window.GetWidth(), window.GetHeight()));
}

void Escena::dibujar(SDL2pp::Renderer &renderer, const SDL2pp::Window &window,
                     SectorTypeDto zona, const Camara &camara) {
  int camara_x = camara.obtener_x();
  int camara_y = camara.obtener_y();
  Mapa &mapa_actual = mapas.de(zona);

  if (zona == SectorTypeDto::CABIN) {
    dibujar_granja_de_fondo(renderer, window, camara);
  }

  mapa_actual.dibujar(renderer, camara_x, camara_y, window.GetWidth(),
                      window.GetHeight());
  decoraciones.dibujar(renderer, mapa_actual.obtener_decoraciones(), camara_x,
                       camara_y);

  // Lo que va encima del mapa
  if (zona == SectorTypeDto::CAVERN) {
    caverna.dibujar(renderer, camara_x, camara_y);
  } else if (zona == SectorTypeDto::FARM) {
    granja.dibujar(renderer, camara_x, camara_y);
    alrededores.dibujar(renderer, camara_x, camara_y, window.GetWidth(),
                        window.GetHeight());
  } else if (zona == SectorTypeDto::VILLAGE) {
    pueblo.dibujar(renderer, camara_x, camara_y);
  } else if (zona == SectorTypeDto::COMMUNITY_CENTER) {
    centro.dibujar(renderer, camara_x, camara_y);
  } else if (zona == SectorTypeDto::CABIN) {
    muebles_cabana.dibujar(renderer, camara_x, camara_y);
  }
}

Caverna &Escena::obtener_caverna() { return caverna; }

Pueblo &Escena::obtener_pueblo() { return pueblo; }

CentroComunitario &Escena::obtener_centro() { return centro; }

MapaMundo &Escena::obtener_mapa_mundo() { return mapa_mundo; }

bool Escena::hay_cama_en_la_cabana(int tile_x, int tile_y) const {
  return muebles_cabana.hay_cama(tile_x, tile_y);
}
