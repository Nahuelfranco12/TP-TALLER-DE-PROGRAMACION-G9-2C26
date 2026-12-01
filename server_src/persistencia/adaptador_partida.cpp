#include "adaptador_partida.h"

#include <cstddef>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

#include "../game/cheatable/growth_cheat.h"
#include "../game/entities/bed.h"
#include "../game/entities/chest.h"
#include "../game/entities/crop.h"
#include "../game/entities/decoration.h"
#include "../game/inventory/bed_item.h"
#include "../game/inventory/item_factory.h"
#include "constantes_persistencia.h"
#include "ids_partida.h"

namespace {
ItemSubtype subtipoDe(const ItemState &item) {
  switch (item.type) {
  case ItemType::MINERAL:
    return static_cast<MineralTypes>(item.subtype);
  case ItemType::SEED:
  case ItemType::CROP:
    return static_cast<CropTypes>(item.subtype);
  case ItemType::ANIMAL_PRODUCT:
  case ItemType::ANIMAL:
    return static_cast<AnimalType>(item.subtype);
  case ItemType::FURNITURE:
    return static_cast<FurnitureType>(item.subtype);
  case ItemType::DECORATION_PRODUCT:
    break;
  }
  throw std::logic_error(ERROR_ADAPTADOR_ITEM_SIN_SUBTIPO);
}

bool estaDentroDe(const Sector &sector, Position posicion) {
  return posicion.x < sector.getWidth() && posicion.y < sector.getHeight();
}

bool estaDentroDe(const SectorState &sector, Position posicion) {
  return posicion.x < sector.width && posicion.y < sector.height;
}

void actualizarCama(std::vector<CamaGuardada> &camas, CamaGuardada cama) {
  for (CamaGuardada &guardada : camas) {
    // cppcheck-suppress useStlAlgorithm
    if (guardada.duenio == cama.duenio) {
      guardada = std::move(cama);
      return;
    }
  }
  camas.push_back(std::move(cama));
}

void actualizarCamas(std::vector<CamaGuardada> &camas, const World &mundo,
                     const WorldState &estado) {
  const std::map<int, Player *> jugadores = mundo.getPlayers();
  for (const SectorState &sector : estado.sectors)
    for (const EntityState &entidad : sector.entities) {
      if (entidad.type != EntityTypes::FURNITURE ||
          entidad.furniture.type != FurnitureType::BED ||
          !estaDentroDe(sector, entidad.position))
        continue;
      auto duenio = jugadores.find(entidad.bed.ownerId);
      if (duenio == jugadores.end())
        continue;
      actualizarCama(camas,
                     CamaGuardada{duenio->second->getName(), sector.id,
                                  entidad.position.x, entidad.position.y});
    }
}

bool esGuardable(const ItemState &item) {
  bool esCama = item.type == ItemType::FURNITURE &&
                static_cast<FurnitureType>(item.subtype) == FurnitureType::BED;
  return item.type != ItemType::DECORATION_PRODUCT && !esCama;
}

ItemGuardado itemGuardadoDe(const ItemState &item) {
  return ItemGuardado{item.type, subtipoDe(item), item.quality, item.count};
}

std::vector<ItemGuardado> itemsGuardablesDe(const InventoryState &inventario) {
  std::vector<ItemGuardado> items;
  for (const ItemState &item : inventario.items)
    if (esGuardable(item))
      items.push_back(itemGuardadoDe(item));
  return items;
}

OutfitGuardado outfitGuardadoDe(const PlayerOutfitState &outfit) {
  return OutfitGuardado{
      static_cast<int>(outfit.hat), static_cast<int>(outfit.hairs),
      static_cast<int>(outfit.tshirt), static_cast<int>(outfit.pants)};
}

JugadorGuardado jugadorGuardadoDe(const Player &jugador) {
  PlayerState estado = jugador.state();
  return JugadorGuardado{jugador.getName(),
                         outfitGuardadoDe(estado.outfit), estado.life,
                         estado.energy, estado.coins,
                         itemsGuardablesDe(estado.inventory)};
}

void actualizarJugador(std::vector<JugadorGuardado> &jugadores,
                       JugadorGuardado jugador) {
  for (JugadorGuardado &guardado : jugadores) {
    // cppcheck-suppress useStlAlgorithm
    if (guardado.nombre == jugador.nombre) {
      guardado = std::move(jugador);
      return;
    }
  }
  jugadores.push_back(std::move(jugador));
}

std::vector<CeldaGuardada> aradasDe(const Sector &granja) {
  std::vector<CeldaGuardada> aradas;
  for (std::size_t x = 0; x < granja.getWidth(); ++x)
    for (std::size_t y = 0; y < granja.getHeight(); ++y)
      if (granja.isTilled(Position(x, y)))
        aradas.push_back(CeldaGuardada{x, y});
  return aradas;
}

CultivoGuardado cultivoGuardadoDe(const EntityState &entidad) {
  const CropState &cultivo = entidad.crop;
  return CultivoGuardado{
      cultivo.type,        entidad.position.x,        entidad.position.y,
      cultivo.growthTicks, cultivo.sinceWatered,      cultivo.thirstyTicks,
      cultivo.readyTicks,  cultivo.extraHarvestsLeft, cultivo.luck};
}

bool esCofre(const EntityState &entidad) {
  return entidad.type == EntityTypes::FURNITURE &&
         entidad.furniture.type == FurnitureType::CHEST;
}

CofreGuardado cofreGuardadoDe(IdSector sector, const EntityState &entidad) {
  return CofreGuardado{sector, entidad.position.x, entidad.position.y,
                       itemsGuardablesDe(entidad.chest.inventory)};
}

std::vector<CofreGuardado> cofresDe(const WorldState &estado) {
  std::vector<CofreGuardado> cofres;
  for (const SectorState &sector : estado.sectors)
    for (const EntityState &entidad : sector.entities)
      if (esCofre(entidad) && estaDentroDe(sector, entidad.position))
        cofres.push_back(cofreGuardadoDe(sector.id, entidad));
  return cofres;
}

bool esDecoracion(const EntityState &entidad) {
  return entidad.type == EntityTypes::FURNITURE &&
         entidad.furniture.type != FurnitureType::CHEST &&
         entidad.furniture.type != FurnitureType::BED;
}

DecoracionGuardada decoracionGuardadaDe(IdSector sector,
                                        const EntityState &entidad) {
  return DecoracionGuardada{sector, entidad.furniture.type,
                            entidad.position.x, entidad.position.y};
}

std::vector<DecoracionGuardada> decoracionesDe(const WorldState &estado) {
  std::vector<DecoracionGuardada> decoraciones;
  for (const SectorState &sector : estado.sectors)
    for (const EntityState &entidad : sector.entities)
      if (esDecoracion(entidad) && estaDentroDe(sector, entidad.position))
        decoraciones.push_back(decoracionGuardadaDe(sector.id, entidad));
  return decoraciones;
}

AnimalGuardado animalGuardadoDe(const EntityState &entidad) {
  return AnimalGuardado{entidad.animal.type, entidad.position.x,
                        entidad.position.y, entidad.animal.is_ready,
                        entidad.animal.progress};
}

std::vector<AnimalGuardado> animalesDe(const WorldState &estado) {
  std::vector<AnimalGuardado> animales;
  for (const SectorState &sector : estado.sectors)
    if (sector.id == IdSector::FARM)
      for (const EntityState &entidad : sector.entities)
        if (entidad.type == EntityTypes::ANIMAL &&
            estaDentroDe(sector, entidad.position))
          animales.push_back(animalGuardadoDe(entidad));
  return animales;
}

std::vector<CultivoGuardado> cultivosDe(const WorldState &estado) {
  std::vector<CultivoGuardado> cultivos;
  for (const SectorState &sector : estado.sectors)
    if (sector.id == IdSector::FARM)
      for (const EntityState &entidad : sector.entities)
        if (entidad.type == EntityTypes::CROP &&
            estaDentroDe(sector, entidad.position))
          cultivos.push_back(cultivoGuardadoDe(entidad));
  return cultivos;
}

using TablaPrecios = std::vector<std::pair<ClaveItem, int>>;

const TablaPrecios &tablaPrecios() {
  static const TablaPrecios tabla{
      {{ItemType::SEED, CropTypes::STRAWBERRY}, PRICE_SEED},
      {{ItemType::SEED, CropTypes::GREEN_ONION}, PRICE_SEED},
      {{ItemType::SEED, CropTypes::POTATO}, PRICE_SEED},
      {{ItemType::SEED, CropTypes::PUMPKIN}, PRICE_SEED},
      {{ItemType::CROP, CropTypes::STRAWBERRY}, PRICE_STRAWBERRY},
      {{ItemType::CROP, CropTypes::GREEN_ONION}, PRICE_GREEN_ONION},
      {{ItemType::CROP, CropTypes::POTATO}, PRICE_POTATO},
      {{ItemType::CROP, CropTypes::PUMPKIN}, PRICE_PUMPKIN},
      {{ItemType::MINERAL, MineralTypes::GOLD}, PRICE_GOLD},
      {{ItemType::MINERAL, MineralTypes::IRON}, PRICE_IRON},
      {{ItemType::MINERAL, MineralTypes::LAPIZLAZULI}, PRICE_LAPIZLAZULI},
      {{ItemType::MINERAL, MineralTypes::COAL}, PRICE_COAL},
      {{ItemType::ANIMAL_PRODUCT, AnimalType::COW}, PRICE_MILK},
      {{ItemType::ANIMAL_PRODUCT, AnimalType::CHICKEN}, PRICE_EGG},
      {{ItemType::ANIMAL, AnimalType::COW}, PRICE_COW},
      {{ItemType::ANIMAL, AnimalType::CHICKEN}, PRICE_CHICKEN},
      {{ItemType::FURNITURE, FurnitureType::CHEST}, PRICE_CHEST},
      {{ItemType::FURNITURE, FurnitureType::CHAIR}, PRICE_CHAIR},
      {{ItemType::FURNITURE, FurnitureType::TABLE}, PRICE_TABLE},
      {{ItemType::FURNITURE, FurnitureType::NIGHTSTAND}, PRICE_NIGHTSTAND},
      {{ItemType::FURNITURE, FurnitureType::FIREPLACE}, PRICE_FIREPLACE},
      {{ItemType::FURNITURE, FurnitureType::VASE}, PRICE_VASE},
      {{ItemType::FURNITURE, FurnitureType::SOFA}, PRICE_SOFA},
      {{ItemType::FURNITURE, FurnitureType::CRATE}, PRICE_CRATE},
      {{ItemType::FURNITURE, FurnitureType::BARREL}, PRICE_BARREL},
      {{ItemType::FURNITURE, FurnitureType::FLOWER_POT}, PRICE_FLOWER_POT},
      {{ItemType::FURNITURE, FurnitureType::SUNFLOWER}, PRICE_SUNFLOWER},
      {{ItemType::FURNITURE, FurnitureType::WELL}, PRICE_WELL}};
  return tabla;
}

int precioDe(const ClaveItem &clave) {
  for (const auto &[claveTabla, precio] : tablaPrecios())
    if (claveTabla == clave)
      return precio;
  throw std::logic_error(ERROR_ADAPTADOR_ITEM_SIN_PRECIO);
}

int subtipoEntero(const ItemSubtype &subtipo) {
  return std::visit([](auto valor) { return static_cast<int>(valor); },
                    subtipo);
}

std::unique_ptr<Item> crearItem(const ItemGuardado &item) {
  const ItemFactory fabrica;
  return fabrica.create(item.tipo, subtipoEntero(item.subtipo),
                        precioDe(ClaveItem{item.tipo, item.subtipo}),
                        item.calidad);
}

void vaciarInventario(Player &jugador) {
  Inventory &inventario = jugador.getInventory();
  const PlayerState estado = jugador.state();
  for (const ItemState &item : estado.inventory.items) {
    if (esGuardable(item)) {
      std::unique_ptr<Item> muestra = crearItem(itemGuardadoDe(item));
      inventario.remove(*muestra, inventario.countOf(*muestra));
    }
  }
}

void cargarItems(Inventory &inventario,
                 const std::vector<ItemGuardado> &items) {
  for (const ItemGuardado &item : items)
    for (int i = 0; i < item.cantidad; ++i)
      if (!inventario.addItem(crearItem(item))) {
        std::cerr << ERROR_ADAPTADOR_INVENTARIO_LLENO
                  << idDe(ClaveItem{item.tipo, item.subtipo}) << '\n';
        return;
      }
}

Sector *sectorParaRestaurar(World &mundo, IdSector id, Position posicion) {
  Sector *sector = mundo.getSector(id);
  if (sector != nullptr && estaDentroDe(*sector, posicion))
    return sector;
  std::cerr << ERROR_ADAPTADOR_FUERA_DEL_MAPA << idDe(id) << '\n';
  return nullptr;
}

void restaurarArada(World &mundo, const CeldaGuardada &celda) {
  Position posicion(celda.x, celda.y);
  Sector *granja = sectorParaRestaurar(mundo, IdSector::FARM, posicion);
  if (granja != nullptr)
    granja->till(posicion);
}

void restaurarCofre(World &mundo, const CofreGuardado &guardado) {
  Position posicion(guardado.x, guardado.y);
  Sector *sector = sectorParaRestaurar(mundo, guardado.sector, posicion);
  if (sector == nullptr)
    return;
  std::unique_ptr<Chest> cofre = std::make_unique<Chest>(posicion);
  cargarItems(cofre->getInventory(), guardado.inventario);
  std::unique_ptr<Entity> entidad = std::move(cofre);
  if (!sector->tryAddEntity(entidad, posicion))
    throw std::runtime_error(ERROR_ADAPTADOR_COFRE_OCUPADO);
}

void restaurarDecoracion(World &mundo, const DecoracionGuardada &guardada) {
  Position posicion(guardada.x, guardada.y);
  Sector *sector = sectorParaRestaurar(mundo, guardada.sector, posicion);
  if (sector == nullptr)
    return;
  std::unique_ptr<Entity> decoracion =
      std::make_unique<Decoration>(posicion, guardada.tipo);
  if (!sector->tryAddEntity(decoracion, posicion))
    throw std::runtime_error(ERROR_ADAPTADOR_DECORACION_OCUPADA);
}

void restaurarCultivo(World &mundo, const CultivoGuardado &guardado) {
  Position posicion(guardado.x, guardado.y);
  Sector *granja = sectorParaRestaurar(mundo, IdSector::FARM, posicion);
  if (granja == nullptr)
    return;
  std::unique_ptr<Entity> cultivo = std::make_unique<Crop>(
      posicion, guardado.tipo, guardado.crecimiento, guardado.desdeRiego,
      guardado.conSed, guardado.maduro, guardado.cosechasExtra,
      guardado.suerte);
  if (!granja->tryAddEntity(cultivo, posicion))
    throw std::runtime_error(ERROR_ADAPTADOR_CULTIVO_OCUPADO);
}

void restaurarAnimal(World &mundo, const AnimalGuardado &guardado) {
  Position posicion(guardado.x, guardado.y);
  Sector *granja = sectorParaRestaurar(mundo, IdSector::FARM, posicion);
  if (granja == nullptr)
    return;
  if (!mundo.spawnAnimal(IdSector::FARM, posicion, guardado.tipo,
                         guardado.progreso))
    throw std::runtime_error(ERROR_ADAPTADOR_ANIMAL_OCUPADO);
  if (!guardado.listo)
    return;
  IGrowthCheat *animal = dynamic_cast<IGrowthCheat *>(granja->getEntity(posicion));
  if (animal != nullptr)
    animal->growthCheat();
}

} // namespace

PartidaGuardada extraerPartida(const World &mundo,
                               const PartidaGuardada &anterior) {
  const Sector *granja = mundo.getSector(IdSector::FARM);
  if (granja == nullptr)
    throw std::logic_error(ERROR_ADAPTADOR_SIN_GRANJA);

  const WorldState estado = mundo.state();
  PartidaGuardada partida = anterior;
  if (partida.nombre.empty())
    partida.nombre = estado.name;
  if (partida.codigo.empty())
    partida.codigo = estado.code;
  partida.dia = estado.dayNumber;
  for (const auto &[id, jugador] : mundo.getPlayers())
    actualizarJugador(partida.jugadores, jugadorGuardadoDe(*jugador));
  partida.multiplayer =
      partida.jugadores.size() >= MINIMO_JUGADORES_MULTIPLAYER;
  partida.granja.aradas = aradasDe(*granja);
  partida.granja.cultivos = cultivosDe(estado);
  partida.granja.cofres = cofresDe(estado);
  partida.granja.animales = animalesDe(estado);
  partida.granja.decoraciones = decoracionesDe(estado);
  actualizarCamas(partida.camas, mundo, estado);
  return partida;
}

void restaurarJugador(Player &jugador, const JugadorGuardado &guardado) {
  jugador.setLife(guardado.vida);
  jugador.setEnergy(guardado.energia);
  jugador.setCoins(guardado.oro);
  vaciarInventario(jugador);
  cargarItems(jugador.getInventory(), guardado.inventario);
}

void restaurarPartida(World &mundo, const PartidaGuardada &partida) {
  if (mundo.getSector(IdSector::FARM) == nullptr)
    throw std::logic_error(ERROR_ADAPTADOR_SIN_GRANJA);
  mundo.setDayNumber(partida.dia);
  for (const CeldaGuardada &celda : partida.granja.aradas)
    restaurarArada(mundo, celda);
  for (const CultivoGuardado &cultivo : partida.granja.cultivos)
    restaurarCultivo(mundo, cultivo);
  for (const CofreGuardado &cofre : partida.granja.cofres)
    restaurarCofre(mundo, cofre);
  for (const AnimalGuardado &animal : partida.granja.animales)
    restaurarAnimal(mundo, animal);
  for (const DecoracionGuardada &decoracion : partida.granja.decoraciones)
    restaurarDecoracion(mundo, decoracion);
}

void restaurarCama(World &mundo, Player &jugador,
                   const PartidaGuardada &partida) {
  for (const CamaGuardada &cama : partida.camas) {
    if (cama.duenio != jugador.getName())
      continue;
    Position posicion(cama.x, cama.y);
    Sector *sector = sectorParaRestaurar(mundo, cama.sector, posicion);
    if (sector == nullptr)
      return;
    Bed *existente = dynamic_cast<Bed *>(sector->getEntity(posicion));
    if (existente) {
      existente->setOwnerId(jugador.getId());
    } else {
      std::unique_ptr<Entity> entidad =
          std::make_unique<Bed>(posicion, jugador.getId());
      if (!sector->tryAddEntity(entidad, posicion))
        return;
    }
    jugador.getInventory().remove(BedItem(jugador.getId()), 1);
    return;
  }
}
