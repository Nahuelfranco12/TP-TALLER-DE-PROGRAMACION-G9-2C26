#ifndef FORMATO_TOML_PARTIDA_H_
#define FORMATO_TOML_PARTIDA_H_

#include <cstddef>
#include <cstdint>
#include <string>
#include <toml++/toml.hpp>
#include <vector>

#include "partida_guardada.h"

class FormatoTomlPartida {
public:
  static toml::table aToml(const PartidaGuardada &partida);
  static PartidaGuardada desdeToml(const toml::table &raiz);

private:
  static std::int64_t entero(std::size_t valor);
  template <typename T>
  static toml::array arrayDe(const std::vector<T> &elementos,
                             toml::table (*convertir)(const T &));
  static toml::table tablaOutfit(const OutfitGuardado &outfit);
  static toml::table tablaItem(const ItemGuardado &item);
  static toml::table tablaCelda(const CeldaGuardada &celda);
  static toml::table tablaCultivo(const CultivoGuardado &cultivo);
  static toml::table tablaCofre(const CofreGuardado &cofre);
  static toml::table tablaAnimal(const AnimalGuardado &animal);
  static toml::table tablaDecoracion(const DecoracionGuardada &decoracion);
  static toml::table tablaCama(const CamaGuardada &cama);
  static toml::table tablaJugador(const JugadorGuardado &jugador);
  static toml::table tablaGranja(const GranjaGuardada &granja);
  static toml::table tablaMeta(const MetaGuardada &meta);
  static toml::table tablaSet(const SetGuardado &set);

  template <typename T>
  static T leerId(const toml::table &tabla, const char *clave,
                  const std::string &donde);
  static int leerRopa(const toml::table &tabla, const char *clave,
                      const std::string &donde, int cantidad);
  static OutfitGuardado outfitDe(const toml::table &jugador,
                                 const std::string &donde);
  static ItemGuardado itemDe(const toml::table &tabla,
                             const std::string &donde);
  static CeldaGuardada celdaDe(const toml::table &tabla,
                               const std::string &donde);
  static CultivoGuardado cultivoDe(const toml::table &tabla,
                                   const std::string &donde);
  static CofreGuardado cofreDe(const toml::table &tabla,
                               const std::string &donde);
  static AnimalGuardado animalDe(const toml::table &tabla,
                                 const std::string &donde);
  static DecoracionGuardada decoracionDe(const toml::table &tabla,
                                         const std::string &donde);
  static CamaGuardada camaDe(const toml::table &tabla,
                             const std::string &donde);
  static JugadorGuardado jugadorDe(const toml::table &tabla,
                                   const std::string &donde);
  static GranjaGuardada granjaDe(const toml::table &raiz);
  static MetaGuardada metaDe(const toml::table &tabla,
                             const std::string &donde);
  static SetGuardado setDe(const toml::table &tabla, const std::string &donde);
};

#endif // FORMATO_TOML_PARTIDA_H_
