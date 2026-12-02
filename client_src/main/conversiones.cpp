#include "conversiones.h"

#include "../constantes_sdl.h"

const int Conversiones::SOMBREROS_SDL[] = ROPA_SOMBREROS_SDL;
const int Conversiones::PELOS_SDL[] = ROPA_PELOS_SDL;
const int Conversiones::PANTALONES_SDL[] = ROPA_PANTALONES_SDL;
const int Conversiones::REMERAS_SDL[] = ROPA_REMERAS_SDL;

Direccion Conversiones::direccion_de(DirectionDto direccion) {
  switch (direccion) {
  case DirectionDto::Up:
    return ARRIBA;
  case DirectionDto::Down:
    return ABAJO;
  case DirectionDto::Left:
    return IZQUIERDA;
  default:
    return DERECHA;
  }
}

bool Conversiones::es_semilla(ItemTypeDto item, CropTypeDto &cultivo) {
  switch (item) {
  case ItemTypeDto::SEED_STRAWBERRY:
    cultivo = CropTypeDto::STRAWBERRY;
    return true;
  case ItemTypeDto::SEED_GREEN_ONION:
    cultivo = CropTypeDto::GREEN_ONION;
    return true;
  case ItemTypeDto::SEED_POTATO:
    cultivo = CropTypeDto::POTATO;
    return true;
  case ItemTypeDto::SEED_PUMPKIN:
    cultivo = CropTypeDto::PUMPKIN;
    return true;
  default:
    return false;
  }
}

Frente Conversiones::frente_de(const Personaje &personaje) {
  Frente frente{DirectionDto::Up, personaje.obtener_tile_x(),
                personaje.obtener_tile_y()};

  switch (personaje.obtener_direccion()) {
  case ARRIBA:
    frente.direccion = DirectionDto::Up;
    frente.y--;
    break;
  case ABAJO:
    frente.direccion = DirectionDto::Down;
    frente.y++;
    break;
  case IZQUIERDA:
    frente.direccion = DirectionDto::Left;
    frente.x--;
    break;
  case DERECHA:
    frente.direccion = DirectionDto::Right;
    frente.x++;
    break;
  }
  return frente;
}

void Conversiones::vestir(Personaje &personaje, int sombrero, int pelo,
                          int pantalon, int remera) {
  personaje.vestir(SOMBREROS_SDL[sombrero], PELOS_SDL[pelo],
                   PANTALONES_SDL[pantalon], REMERAS_SDL[remera]);
}
