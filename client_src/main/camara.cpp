#include "camara.h"

#include "../constantes_sdl.h"

void Camara::centrar(const Personaje &personaje, int ancho_ventana,
                     int alto_ventana) {
  x = personaje.obtener_tile_x() * TAMANIO_TILE + TAMANIO_TILE / 2 -
      ancho_ventana / 2;
  y = personaje.obtener_tile_y() * TAMANIO_TILE - alto_ventana / 2;
}

void Camara::guardar_granja() {
  granja_x = x;
  granja_y = y;
}

int Camara::obtener_x() const { return x; }

int Camara::obtener_y() const { return y; }

int Camara::obtener_granja_x() const { return granja_x; }

int Camara::obtener_granja_y() const { return granja_y; }
