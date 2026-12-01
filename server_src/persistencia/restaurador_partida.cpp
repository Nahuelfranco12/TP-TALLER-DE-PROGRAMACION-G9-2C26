#include "restaurador_partida.h"

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <variant>

#include "../game/cheatable/growth_cheat.h"
#include "../game/entities/bed.h"
#include "../game/entities/chest.h"
#include "../game/entities/crop.h"
#include "../game/entities/decoration.h"
#include "../game/inventory/bed_item.h"
#include "constantes_persistencia.h"
#include "ids_partida.h"

RestauradorPartida::RestauradorPartida(World &mundo) : mundo(mundo) {}

void RestauradorPartida::restaurarMundo(const PartidaGuardada &partida) {
  if (mundo.getSector(IdSector::FARM) == nullptr)
    throw std::logic_error(ERROR_ADAPTADOR_SIN_GRANJA);
  mundo.setDayNumber(partida.dia);
  for (const CeldaGuardada &celda : partida.granja.aradas)
    restaurarArada(celda);
  for (const CultivoGuardado &cultivo : partida.granja.cultivos)
    restaurarCultivo(cultivo);
  for (const CofreGuardado &cofre : partida.granja.cofres)
    restaurarCofre(cofre);
  for (const AnimalGuardado &animal : partida.granja.animales)
    restaurarAnimal(animal);
  for (const DecoracionGuardada &decoracion : partida.granja.decoraciones)
    restaurarDecoracion(decoracion);
  restaurarSets(partida.sets);
}

void RestauradorPartida::restaurarJugador(
    Player &jugador, const JugadorGuardado &guardado) const {
  jugador.setLife(guardado.vida);
  jugador.setEnergy(guardado.energia);
  jugador.setCoins(guardado.oro);
  vaciarInventario(jugador);
  cargarItems(jugador.getInventory(), guardado.inventario);
}

void RestauradorPartida::restaurarCama(Player &jugador,
                                       const std::vector<CamaGuardada> &camas) {
  auto cama =
      std::ranges::find(camas, jugador.getName(), &CamaGuardada::duenio);
  if (cama == camas.end())
    return;
  Position posicion(cama->x, cama->y);
  Sector *sector = sectorParaRestaurar(cama->sector, posicion);
  if (sector == nullptr || !ubicarCama(*sector, posicion, jugador.getId()))
    return;
  jugador.getInventory().remove(BedItem(jugador.getId()), 1);
  ubicarJugadorJuntoA(jugador, *sector, posicion);
}

Sector *RestauradorPartida::sectorParaRestaurar(IdSector id,
                                                Position posicion) {
  Sector *sector = mundo.getSector(id);
  if (sector != nullptr && estaDentroDe(*sector, posicion))
    return sector;
  std::cerr << ERROR_ADAPTADOR_FUERA_DEL_MAPA << idDe(id) << '\n';
  return nullptr;
}

void RestauradorPartida::restaurarArada(const CeldaGuardada &celda) {
  Position posicion(celda.x, celda.y);
  Sector *granja = sectorParaRestaurar(IdSector::FARM, posicion);
  if (granja != nullptr)
    granja->till(posicion);
}

void RestauradorPartida::restaurarCultivo(const CultivoGuardado &guardado) {
  Position posicion(guardado.x, guardado.y);
  Sector *granja = sectorParaRestaurar(IdSector::FARM, posicion);
  if (granja == nullptr)
    return;
  std::unique_ptr<Entity> cultivo = std::make_unique<Crop>(
      posicion, guardado.tipo, guardado.crecimiento, guardado.desdeRiego,
      guardado.conSed, guardado.maduro, guardado.cosechasExtra,
      guardado.suerte);
  if (!granja->tryAddEntity(cultivo, posicion))
    throw std::runtime_error(ERROR_ADAPTADOR_CULTIVO_OCUPADO);
}

void RestauradorPartida::restaurarCofre(const CofreGuardado &guardado) {
  Position posicion(guardado.x, guardado.y);
  Sector *sector = sectorParaRestaurar(guardado.sector, posicion);
  if (sector == nullptr)
    return;
  std::unique_ptr<Chest> cofre = std::make_unique<Chest>(posicion);
  cargarItems(cofre->getInventory(), guardado.inventario);
  std::unique_ptr<Entity> entidad = std::move(cofre);
  if (!sector->tryAddEntity(entidad, posicion))
    throw std::runtime_error(ERROR_ADAPTADOR_COFRE_OCUPADO);
}

void RestauradorPartida::restaurarAnimal(const AnimalGuardado &guardado) {
  Position posicion(guardado.x, guardado.y);
  const Sector *granja = sectorParaRestaurar(IdSector::FARM, posicion);
  if (granja == nullptr)
    return;
  if (!mundo.spawnAnimal(IdSector::FARM, posicion, guardado.tipo,
                         guardado.progreso))
    throw std::runtime_error(ERROR_ADAPTADOR_ANIMAL_OCUPADO);
  if (!guardado.listo)
    return;
  auto *animal = dynamic_cast<IGrowthCheat *>(granja->getEntity(posicion));
  if (animal != nullptr)
    animal->growthCheat();
}

void RestauradorPartida::restaurarDecoracion(
    const DecoracionGuardada &guardada) {
  Position posicion(guardada.x, guardada.y);
  Sector *sector = sectorParaRestaurar(guardada.sector, posicion);
  if (sector == nullptr)
    return;
  std::unique_ptr<Entity> decoracion =
      std::make_unique<Decoration>(posicion, guardada.tipo);
  if (!sector->tryAddEntity(decoracion, posicion))
    throw std::runtime_error(ERROR_ADAPTADOR_DECORACION_OCUPADA);
}

void RestauradorPartida::restaurarSets(const std::vector<SetGuardado> &sets) {
  const std::vector<std::unique_ptr<Set>> &actuales = mundo.getSets();
  for (const SetGuardado &guardado : sets) {
    auto set = std::ranges::find_if(
        actuales, [&guardado](const std::unique_ptr<Set> &actual) {
          return actual->type() == guardado.tipo;
        });
    if (set == actuales.end())
      continue;
    restaurarSet(**set, guardado);
    if (guardado.premioCobrado)
      mundo.rewardedSets.insert(guardado.tipo);
  }
}

void RestauradorPartida::restaurarSet(Set &set, const SetGuardado &guardado) {
  for (const MetaGuardada &meta : guardado.metas)
    set.complete(
        std::visit([](auto valor) -> GoalTypes { return valor; }, meta.meta),
        meta.actual);
  if (guardado.completo && !set.isComplete())
    set.cheatComplete();
}

void RestauradorPartida::vaciarInventario(Player &jugador) const {
  Inventory &inventario = jugador.getInventory();
  const PlayerState estadoJugador = jugador.state();
  for (const ItemState &item : estadoJugador.inventory.items) {
    if (!ConversorItems::esGuardable(item))
      continue;
    std::unique_ptr<Item> muestra =
        items.crear(ConversorItems::guardadoDe(item));
    inventario.remove(*muestra, inventario.countOf(*muestra));
  }
}

void RestauradorPartida::cargarItems(
    Inventory &inventario, const std::vector<ItemGuardado> &guardados) const {
  for (const ItemGuardado &item : guardados)
    for (int i = 0; i < item.cantidad; ++i)
      if (!inventario.addItem(items.crear(item))) {
        std::cerr << ERROR_ADAPTADOR_INVENTARIO_LLENO
                  << idDe(ClaveItem{item.tipo, item.subtipo}) << '\n';
        return;
      }
}

bool RestauradorPartida::ubicarCama(Sector &sector, Position posicion,
                                    int duenio) {
  Bed *existente = dynamic_cast<Bed *>(sector.getEntity(posicion));
  if (existente != nullptr) {
    existente->setOwnerId(duenio);
    return true;
  }
  std::unique_ptr<Entity> cama = std::make_unique<Bed>(posicion, duenio);
  return sector.tryAddEntity(cama, posicion);
}

void RestauradorPartida::ubicarJugadorJuntoA(Player &jugador, Sector &destino,
                                             Position lugar) {
  Sector *origen = jugador.getActualSector();
  Position libre(0, 0);
  if (origen == nullptr || !destino.findFreeNextTo(lugar, libre))
    return;
  std::unique_ptr<Entity> entidad = origen->removeEntity(jugador.position);
  if (!entidad)
    return;
  if (destino.tryAddEntity(entidad, libre)) {
    jugador.setActualSector(&destino);
    return;
  }
  origen->tryAddEntity(entidad, jugador.position);
}

bool RestauradorPartida::estaDentroDe(const Sector &sector, Position posicion) {
  return posicion.x < sector.getWidth() && posicion.y < sector.getHeight();
}
