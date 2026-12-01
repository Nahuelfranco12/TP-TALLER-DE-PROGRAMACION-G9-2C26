#include "extractor_partida.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

#include "constantes_persistencia.h"
#include "conversor_items.h"

ExtractorPartida::ExtractorPartida(const World &mundo)
    : mundo(mundo), estado(mundo.state()) {}

template <typename T, typename Clave>
void ExtractorPartida::reemplazarOAgregar(std::vector<T> &elementos, T elemento,
                                          Clave T::*clave) {
  auto existente = std::ranges::find(elementos, elemento.*clave, clave);
  if (existente != elementos.end())
    *existente = std::move(elemento);
  else
    elementos.push_back(std::move(elemento));
}

template <typename T, typename Filtro, typename Conversion>
std::vector<T> ExtractorPartida::recolectar(Filtro esBuscada,
                                            Conversion convertir) const {
  std::vector<T> encontrados;
  for (const SectorState &sector : estado.sectors)
    for (const EntityState &entidad : sector.entities)
      if (estaDentroDe(sector, entidad.position) && esBuscada(sector, entidad))
        encontrados.push_back(convertir(sector, entidad));
  return encontrados;
}

PartidaGuardada
ExtractorPartida::extraer(const PartidaGuardada &anterior) const {
  const Sector *granja = mundo.getSector(IdSector::FARM);
  if (granja == nullptr)
    throw std::logic_error(ERROR_ADAPTADOR_SIN_GRANJA);

  PartidaGuardada partida = anterior;
  if (partida.nombre.empty())
    partida.nombre = estado.name;
  if (partida.codigo.empty())
    partida.codigo = estado.code;
  partida.dia = estado.dayNumber;
  actualizarJugadores(partida.jugadores);
  partida.multiplayer =
      partida.jugadores.size() >= MINIMO_JUGADORES_MULTIPLAYER;
  partida.granja = GranjaGuardada{aradasDe(*granja), cultivos(), cofres(),
                                  animales(), decoraciones()};
  actualizarCamas(partida.camas);
  partida.sets = sets();
  return partida;
}

void ExtractorPartida::actualizarJugadores(
    std::vector<JugadorGuardado> &jugadores) const {
  for (const auto &[id, jugador] : mundo.getPlayers())
    reemplazarOAgregar(jugadores, jugadorDe(*jugador),
                       &JugadorGuardado::nombre);
}

void ExtractorPartida::actualizarCamas(std::vector<CamaGuardada> &camas) const {
  const std::map<int, Player *> jugadores = mundo.getPlayers();
  auto esCamaConDuenio = [&jugadores](const SectorState &,
                                      const EntityState &entidad) {
    return esMueble(entidad, FurnitureType::BED) &&
           jugadores.contains(entidad.bed.ownerId);
  };
  auto camaDe = [&jugadores](const SectorState &sector,
                             const EntityState &entidad) {
    return CamaGuardada{jugadores.at(entidad.bed.ownerId)->getName(), sector.id,
                        entidad.position.x, entidad.position.y};
  };
  for (CamaGuardada &cama : recolectar<CamaGuardada>(esCamaConDuenio, camaDe))
    reemplazarOAgregar(camas, std::move(cama), &CamaGuardada::duenio);
}

std::vector<CultivoGuardado> ExtractorPartida::cultivos() const {
  return recolectar<CultivoGuardado>(
      [](const SectorState &sector, const EntityState &entidad) {
        return sector.id == IdSector::FARM && entidad.type == EntityTypes::CROP;
      },
      [](const SectorState &, const EntityState &entidad) {
        const CropState &cultivo = entidad.crop;
        return CultivoGuardado{cultivo.type,         entidad.position.x,
                               entidad.position.y,   cultivo.growthTicks,
                               cultivo.sinceWatered, cultivo.thirstyTicks,
                               cultivo.readyTicks,   cultivo.extraHarvestsLeft,
                               cultivo.luck};
      });
}

std::vector<CofreGuardado> ExtractorPartida::cofres() const {
  return recolectar<CofreGuardado>(
      [](const SectorState &, const EntityState &entidad) {
        return esMueble(entidad, FurnitureType::CHEST);
      },
      [](const SectorState &sector, const EntityState &entidad) {
        return CofreGuardado{
            sector.id, entidad.position.x, entidad.position.y,
            ConversorItems::guardablesDe(entidad.chest.inventory)};
      });
}

std::vector<AnimalGuardado> ExtractorPartida::animales() const {
  return recolectar<AnimalGuardado>(
      [](const SectorState &sector, const EntityState &entidad) {
        return sector.id == IdSector::FARM &&
               entidad.type == EntityTypes::ANIMAL;
      },
      [](const SectorState &, const EntityState &entidad) {
        return AnimalGuardado{entidad.animal.type, entidad.position.x,
                              entidad.position.y, entidad.animal.is_ready,
                              entidad.animal.progress};
      });
}

std::vector<DecoracionGuardada> ExtractorPartida::decoraciones() const {
  return recolectar<DecoracionGuardada>(
      [](const SectorState &, const EntityState &entidad) {
        return esDecoracion(entidad);
      },
      [](const SectorState &sector, const EntityState &entidad) {
        return DecoracionGuardada{sector.id, entidad.furniture.type,
                                  entidad.position.x, entidad.position.y};
      });
}

std::vector<SetGuardado> ExtractorPartida::sets() const {
  std::vector<SetGuardado> guardados;
  for (const SetState &set : estado.sets) {
    SetType tipo = static_cast<SetType>(set.type);
    guardados.push_back(SetGuardado{tipo, set.completed,
                                    mundo.rewardedSets.contains(tipo),
                                    metasDe(tipo, set.goals)});
  }
  return guardados;
}

std::vector<MetaGuardada>
ExtractorPartida::metasDe(SetType tipo,
                          const std::vector<SetGoalState> &metas) {
  std::vector<MetaGuardada> guardadas;
  if (tipo == SetType::FIGHT)
    return guardadas;
  for (const SetGoalState &meta : metas)
    guardadas.push_back(MetaGuardada{idMetaDe(tipo, meta.goal), meta.current});
  return guardadas;
}

IdMeta ExtractorPartida::idMetaDe(SetType tipo, int meta) {
  switch (tipo) {
  case SetType::CROP:
    return static_cast<CropTypes>(meta);
  case SetType::METAL:
    return static_cast<MineralTypes>(meta);
  case SetType::ANIMAL:
    return static_cast<AnimalType>(meta);
  case SetType::FIGHT:
  case SetType::MONEY:
    break;
  }
  return static_cast<MoneyType>(meta);
}

std::vector<CeldaGuardada> ExtractorPartida::aradasDe(const Sector &granja) {
  std::vector<CeldaGuardada> aradas;
  for (std::size_t x = 0; x < granja.getWidth(); ++x)
    for (std::size_t y = 0; y < granja.getHeight(); ++y)
      if (granja.isTilled(Position(x, y)))
        aradas.push_back(CeldaGuardada{x, y});
  return aradas;
}

JugadorGuardado ExtractorPartida::jugadorDe(const Player &jugador) {
  PlayerState estadoJugador = jugador.state();
  return JugadorGuardado{jugador.getName(),
                         outfitDe(estadoJugador.outfit),
                         estadoJugador.life,
                         estadoJugador.energy,
                         estadoJugador.coins,
                         ConversorItems::guardablesDe(estadoJugador.inventory)};
}

OutfitGuardado ExtractorPartida::outfitDe(const PlayerOutfitState &outfit) {
  return OutfitGuardado{
      static_cast<int>(outfit.hat), static_cast<int>(outfit.hairs),
      static_cast<int>(outfit.tshirt), static_cast<int>(outfit.pants)};
}

bool ExtractorPartida::estaDentroDe(const SectorState &sector,
                                    Position posicion) {
  return posicion.x < sector.width && posicion.y < sector.height;
}

bool ExtractorPartida::esMueble(const EntityState &entidad,
                                FurnitureType tipo) {
  return entidad.type == EntityTypes::FURNITURE &&
         entidad.furniture.type == tipo;
}

bool ExtractorPartida::esDecoracion(const EntityState &entidad) {
  return entidad.type == EntityTypes::FURNITURE &&
         entidad.furniture.type != FurnitureType::CHEST &&
         entidad.furniture.type != FurnitureType::BED;
}
