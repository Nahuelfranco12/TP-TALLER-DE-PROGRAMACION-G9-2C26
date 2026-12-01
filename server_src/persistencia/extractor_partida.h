#ifndef EXTRACTOR_PARTIDA_H_
#define EXTRACTOR_PARTIDA_H_

#include <vector>

#include "../game/world.h"
#include "partida_guardada.h"

class ExtractorPartida {
public:
  explicit ExtractorPartida(const World &mundo);

  PartidaGuardada extraer(const PartidaGuardada &anterior) const;

private:
  const World &mundo;
  WorldState estado;

  void actualizarJugadores(std::vector<JugadorGuardado> &jugadores) const;
  void actualizarCamas(std::vector<CamaGuardada> &camas) const;
  std::vector<CultivoGuardado> cultivos() const;
  std::vector<CofreGuardado> cofres() const;
  std::vector<AnimalGuardado> animales() const;
  std::vector<DecoracionGuardada> decoraciones() const;
  std::vector<SetGuardado> sets() const;
  template <typename T, typename Filtro, typename Conversion>
  std::vector<T> recolectar(Filtro esBuscada, Conversion convertir) const;

  static std::vector<CeldaGuardada> aradasDe(const Sector &granja);
  static JugadorGuardado jugadorDe(const Player &jugador);
  static OutfitGuardado outfitDe(const PlayerOutfitState &outfit);
  static std::vector<MetaGuardada>
  metasDe(SetType tipo, const std::vector<SetGoalState> &metas);
  static IdMeta idMetaDe(SetType tipo, int meta);
  static bool estaDentroDe(const SectorState &sector, Position posicion);
  static bool esMueble(const EntityState &entidad, FurnitureType tipo);
  static bool esDecoracion(const EntityState &entidad);
  template <typename T, typename Clave>
  static void reemplazarOAgregar(std::vector<T> &elementos, T elemento,
                                 Clave T::*clave);
};

#endif // EXTRACTOR_PARTIDA_H_
