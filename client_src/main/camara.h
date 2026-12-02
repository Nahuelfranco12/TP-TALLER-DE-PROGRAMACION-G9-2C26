#ifndef MAIN_CAMARA_H
#define MAIN_CAMARA_H

#include "../personaje.h"

// Esquina de la pantalla en píxeles del mapa, centrada en el personaje
class Camara {
private:
  int x = 0;
  int y = 0;
  // La granja que se ve de fondo desde la cabaña
  int granja_x = 0;
  int granja_y = 0;

public:
  void centrar(const Personaje &personaje, int ancho_ventana, int alto_ventana);

  void guardar_granja();

  int obtener_x() const;
  int obtener_y() const;
  int obtener_granja_x() const;
  int obtener_granja_y() const;
};

#endif
