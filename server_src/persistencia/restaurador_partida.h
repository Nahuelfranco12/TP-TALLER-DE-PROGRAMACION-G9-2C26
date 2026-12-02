#ifndef RESTAURADOR_PARTIDA_H_
#define RESTAURADOR_PARTIDA_H_

#include <vector>

#include "../game/sets/set.h"
#include "../game/world.h"
#include "conversor_items.h"
#include "partida_guardada.h"

class RestauradorPartida {
public:
  explicit RestauradorPartida(World &mundo);

  void restaurarMundo(const PartidaGuardada &partida);
  void restaurarJugador(Player &jugador, const JugadorGuardado &guardado) const;
  void restaurarCama(Player &jugador, const std::vector<CamaGuardada> &camas);

private:
  World &mundo;
  ConversorItems items;

  Sector *sectorParaRestaurar(IdSector id, Position posicion);
  void restaurarArada(const CeldaGuardada &celda);
  void restaurarCultivo(const CultivoGuardado &guardado);
  void restaurarCofre(const CofreGuardado &guardado);
  void restaurarAnimal(const AnimalGuardado &guardado);
  void restaurarDecoracion(const DecoracionGuardada &guardada);
  void restaurarSets(const std::vector<SetGuardado> &sets);
  void vaciarInventario(Player &jugador) const;
  void cargarItems(Inventory &inventario,
                   const std::vector<ItemGuardado> &guardados) const;

  static void restaurarSet(Set &set, const SetGuardado &guardado);
  static bool ubicarCama(Sector &sector, Position posicion, int duenio);
  static void ubicarJugadorJuntoA(Player &jugador, Sector &destino,
                                  Position lugar);
  static bool estaDentroDe(const Sector &sector, Position posicion);
};

#endif // RESTAURADOR_PARTIDA_H_
