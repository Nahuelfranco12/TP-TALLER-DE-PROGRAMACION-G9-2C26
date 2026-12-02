#ifndef MAIN_CONVERSIONES_H
#define MAIN_CONVERSIONES_H

#include "../direccion.h"
#include "../personaje.h"
#include "common_src/game_dtos.h"

struct Frente {
  DirectionDto direccion = DirectionDto::Up;
  int x = 0;
  int y = 0;
};

class Conversiones {
private:
  static const int SOMBREROS_SDL[];
  static const int PELOS_SDL[];
  static const int PANTALONES_SDL[];
  static const int REMERAS_SDL[];

public:
  static Direccion direccion_de(DirectionDto direccion);

  static bool es_semilla(ItemTypeDto item, CropTypeDto &cultivo);

  static Frente frente_de(const Personaje &personaje);

  static void vestir(Personaje &personaje, int sombrero, int pelo, int pantalon,
                     int remera);
};

#endif
