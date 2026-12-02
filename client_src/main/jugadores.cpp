#include "jugadores.h"

#include "conversiones.h"

Jugadores::Jugadores(SDL2pp::Renderer &renderer, const DatosPersonaje &elegido)
    : personaje(renderer) {
  Conversiones::vestir(personaje, elegido.ropa.gorro, elegido.ropa.pelo,
                       elegido.ropa.pantalon, elegido.ropa.remera);
}

Personaje &Jugadores::propio() { return personaje; }

Personaje &Jugadores::otro(SDL2pp::Renderer &renderer, const PlayerDto &jugador,
                           bool &recien_llegado) {
  std::unique_ptr<Personaje> &otro = otros[jugador.id];
  recien_llegado = !otro;
  if (recien_llegado) {
    otro = std::make_unique<Personaje>(renderer);
    Conversiones::vestir(*otro, static_cast<int>(jugador.outfit.hat),
                         static_cast<int>(jugador.outfit.hair),
                         static_cast<int>(jugador.outfit.pants),
                         static_cast<int>(jugador.outfit.tshirt));
  }
  return *otro;
}

void Jugadores::quitar_ausentes(const std::set<size_t> &presentes) {
  std::erase_if(otros, [&presentes](const auto &par) {
    return !presentes.contains(par.first);
  });
}

void Jugadores::animar(long vueltas) {
  personaje.animar(vueltas);
  for (auto &par : otros)
    par.second->animar(vueltas);
}

void Jugadores::dibujar(SDL2pp::Renderer &renderer, int camara_x,
                        int camara_y) {
  for (auto &par : otros) {
    par.second->dibujar(renderer, camara_x, camara_y);
  }
  personaje.dibujar(renderer, camara_x, camara_y);
}
