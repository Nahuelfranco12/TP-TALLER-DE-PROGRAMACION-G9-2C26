#include "formato_toml_partida.h"

#include <optional>
#include <stdexcept>
#include <variant>

#include "../../common_src/game_dtos.h"
#include "constantes_persistencia.h"
#include "ids_partida.h"
#include "lectura_toml.h"

std::int64_t FormatoTomlPartida::entero(std::size_t valor) {
  return static_cast<std::int64_t>(valor);
}

template <typename T>
toml::array FormatoTomlPartida::arrayDe(const std::vector<T> &elementos,
                                        toml::table (*convertir)(const T &)) {
  toml::array array;
  for (const T &elemento : elementos)
    array.push_back(convertir(elemento));
  return array;
}

template <typename T>
T FormatoTomlPartida::leerId(const toml::table &tabla, const char *clave,
                             const std::string &donde) {
  return elementoDesdeId<T>(leerValor<std::string>(tabla, clave, donde));
}

toml::table FormatoTomlPartida::aToml(const PartidaGuardada &partida) {
  return toml::table{
      {CLAVE_PARTIDA_VERSION, VERSION_ARCHIVO_PARTIDA},
      {CLAVE_PARTIDA_NOMBRE, partida.nombre},
      {CLAVE_PARTIDA_CODIGO, partida.codigo},
      {CLAVE_PARTIDA_DIA, entero(partida.dia)},
      {CLAVE_PARTIDA_MULTIPLAYER, partida.multiplayer},
      {CLAVE_PARTIDA_JUGADORES, arrayDe(partida.jugadores, tablaJugador)},
      {CLAVE_PARTIDA_GRANJA, tablaGranja(partida.granja)},
      {CLAVE_PARTIDA_CAMAS, arrayDe(partida.camas, tablaCama)},
      {CLAVE_PARTIDA_SETS, arrayDe(partida.sets, tablaSet)}};
}

PartidaGuardada FormatoTomlPartida::desdeToml(const toml::table &raiz) {
  std::optional<std::int64_t> version =
      raiz[CLAVE_PARTIDA_VERSION].value<std::int64_t>();
  if (!version || *version != VERSION_ARCHIVO_PARTIDA)
    throw std::runtime_error(ERROR_PARTIDA_VERSION);

  return PartidaGuardada{
      leerValor<std::string>(raiz, CLAVE_PARTIDA_NOMBRE, {}),
      leerValor<std::string>(raiz, CLAVE_PARTIDA_CODIGO, {}),
      leerEntero<std::size_t>(raiz, CLAVE_PARTIDA_DIA, {}),
      leerValor<bool>(raiz, CLAVE_PARTIDA_MULTIPLAYER, {}),
      leerLista(raiz, CLAVE_PARTIDA_JUGADORES, {}, jugadorDe),
      granjaDe(raiz),
      leerLista(raiz, CLAVE_PARTIDA_CAMAS, {}, camaDe),
      leerLista(raiz, CLAVE_PARTIDA_SETS, {}, setDe)};
}

toml::table FormatoTomlPartida::tablaOutfit(const OutfitGuardado &outfit) {
  toml::table tabla{{CLAVE_PARTIDA_GORRO, outfit.gorro},
                    {CLAVE_PARTIDA_PELO, outfit.pelo},
                    {CLAVE_PARTIDA_REMERA, outfit.remera},
                    {CLAVE_PARTIDA_PANTALON, outfit.pantalon}};
  tabla.is_inline(true);
  return tabla;
}

toml::table FormatoTomlPartida::tablaItem(const ItemGuardado &item) {
  toml::table tabla{
      {CLAVE_PARTIDA_TIPO, idDe(ClaveItem{item.tipo, item.subtipo})},
      {CLAVE_PARTIDA_CALIDAD, idDe(item.calidad)},
      {CLAVE_PARTIDA_CANTIDAD, item.cantidad}};
  tabla.is_inline(true);
  return tabla;
}

toml::table FormatoTomlPartida::tablaCelda(const CeldaGuardada &celda) {
  toml::table tabla{{CLAVE_PARTIDA_X, entero(celda.x)},
                    {CLAVE_PARTIDA_Y, entero(celda.y)}};
  tabla.is_inline(true);
  return tabla;
}

toml::table FormatoTomlPartida::tablaCultivo(const CultivoGuardado &cultivo) {
  return toml::table{
      {CLAVE_PARTIDA_TIPO, idDe(cultivo.tipo)},
      {CLAVE_PARTIDA_X, entero(cultivo.x)},
      {CLAVE_PARTIDA_Y, entero(cultivo.y)},
      {CLAVE_PARTIDA_CRECIMIENTO, entero(cultivo.crecimiento)},
      {CLAVE_PARTIDA_DESDE_RIEGO, entero(cultivo.desdeRiego)},
      {CLAVE_PARTIDA_CON_SED, entero(cultivo.conSed)},
      {CLAVE_PARTIDA_MADURO, entero(cultivo.maduro)},
      {CLAVE_PARTIDA_COSECHAS_EXTRA, entero(cultivo.cosechasExtra)},
      {CLAVE_PARTIDA_SUERTE, cultivo.suerte}};
}

toml::table FormatoTomlPartida::tablaCofre(const CofreGuardado &cofre) {
  return toml::table{
      {CLAVE_PARTIDA_SECTOR, idDe(cofre.sector)},
      {CLAVE_PARTIDA_X, entero(cofre.x)},
      {CLAVE_PARTIDA_Y, entero(cofre.y)},
      {CLAVE_PARTIDA_INVENTARIO, arrayDe(cofre.inventario, tablaItem)}};
}

toml::table FormatoTomlPartida::tablaAnimal(const AnimalGuardado &animal) {
  toml::table tabla{{CLAVE_PARTIDA_TIPO, idDe(animal.tipo)},
                    {CLAVE_PARTIDA_X, entero(animal.x)},
                    {CLAVE_PARTIDA_Y, entero(animal.y)},
                    {CLAVE_PARTIDA_LISTO, animal.listo},
                    {CLAVE_PARTIDA_PROGRESO, entero(animal.progreso)}};
  tabla.is_inline(true);
  return tabla;
}

toml::table
FormatoTomlPartida::tablaDecoracion(const DecoracionGuardada &decoracion) {
  toml::table tabla{{CLAVE_PARTIDA_SECTOR, idDe(decoracion.sector)},
                    {CLAVE_PARTIDA_TIPO, idDe(decoracion.tipo)},
                    {CLAVE_PARTIDA_X, entero(decoracion.x)},
                    {CLAVE_PARTIDA_Y, entero(decoracion.y)}};
  tabla.is_inline(true);
  return tabla;
}

toml::table FormatoTomlPartida::tablaCama(const CamaGuardada &cama) {
  toml::table tabla{{CLAVE_PARTIDA_DUENIO, cama.duenio},
                    {CLAVE_PARTIDA_SECTOR, idDe(cama.sector)},
                    {CLAVE_PARTIDA_X, entero(cama.x)},
                    {CLAVE_PARTIDA_Y, entero(cama.y)}};
  tabla.is_inline(true);
  return tabla;
}

toml::table FormatoTomlPartida::tablaJugador(const JugadorGuardado &jugador) {
  return toml::table{
      {CLAVE_PARTIDA_NOMBRE, jugador.nombre},
      {CLAVE_PARTIDA_OUTFIT, tablaOutfit(jugador.outfit)},
      {CLAVE_PARTIDA_VIDA, jugador.vida},
      {CLAVE_PARTIDA_ENERGIA, jugador.energia},
      {CLAVE_PARTIDA_ORO, jugador.oro},
      {CLAVE_PARTIDA_INVENTARIO, arrayDe(jugador.inventario, tablaItem)}};
}

toml::table FormatoTomlPartida::tablaGranja(const GranjaGuardada &granja) {
  return toml::table{
      {CLAVE_PARTIDA_ARADAS, arrayDe(granja.aradas, tablaCelda)},
      {CLAVE_PARTIDA_CULTIVOS, arrayDe(granja.cultivos, tablaCultivo)},
      {CLAVE_PARTIDA_COFRES, arrayDe(granja.cofres, tablaCofre)},
      {CLAVE_PARTIDA_ANIMALES, arrayDe(granja.animales, tablaAnimal)},
      {CLAVE_PARTIDA_DECORACIONES,
       arrayDe(granja.decoraciones, tablaDecoracion)}};
}

toml::table FormatoTomlPartida::tablaMeta(const MetaGuardada &meta) {
  toml::table tabla{
      {CLAVE_PARTIDA_META,
       std::visit([](auto valor) { return idDe(valor); }, meta.meta)},
      {CLAVE_PARTIDA_ACTUAL, entero(meta.actual)}};
  tabla.is_inline(true);
  return tabla;
}

toml::table FormatoTomlPartida::tablaSet(const SetGuardado &set) {
  return toml::table{{CLAVE_PARTIDA_TIPO, idDe(set.tipo)},
                     {CLAVE_PARTIDA_COMPLETO, set.completo},
                     {CLAVE_PARTIDA_PREMIO_COBRADO, set.premioCobrado},
                     {CLAVE_PARTIDA_METAS, arrayDe(set.metas, tablaMeta)}};
}

int FormatoTomlPartida::leerRopa(const toml::table &tabla, const char *clave,
                                 const std::string &donde, int cantidad) {
  int indice = leerEntero<int>(tabla, clave, donde);
  if (indice < 0 || indice >= cantidad)
    return ROPA_POR_DEFECTO;
  return indice;
}

OutfitGuardado FormatoTomlPartida::outfitDe(const toml::table &jugador,
                                            const std::string &donde) {
  const toml::table &tabla = leerSubtabla(jugador, CLAVE_PARTIDA_OUTFIT, donde);
  std::string lugar = rutaDelCampo(donde, CLAVE_PARTIDA_OUTFIT);
  return OutfitGuardado{
      leerRopa(tabla, CLAVE_PARTIDA_GORRO, lugar, CANTIDAD_GORROS),
      leerRopa(tabla, CLAVE_PARTIDA_PELO, lugar, CANTIDAD_PELOS),
      leerRopa(tabla, CLAVE_PARTIDA_REMERA, lugar, CANTIDAD_REMERAS),
      leerRopa(tabla, CLAVE_PARTIDA_PANTALON, lugar, CANTIDAD_PANTALONES)};
}

ItemGuardado FormatoTomlPartida::itemDe(const toml::table &tabla,
                                        const std::string &donde) {
  ClaveItem clave = leerId<ClaveItem>(tabla, CLAVE_PARTIDA_TIPO, donde);
  return ItemGuardado{clave.tipo, clave.subtipo,
                      leerId<CropQuality>(tabla, CLAVE_PARTIDA_CALIDAD, donde),
                      leerEntero<int>(tabla, CLAVE_PARTIDA_CANTIDAD, donde)};
}

CeldaGuardada FormatoTomlPartida::celdaDe(const toml::table &tabla,
                                          const std::string &donde) {
  return CeldaGuardada{leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_X, donde),
                       leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_Y, donde)};
}

CultivoGuardado FormatoTomlPartida::cultivoDe(const toml::table &tabla,
                                              const std::string &donde) {
  return CultivoGuardado{
      leerId<CropTypes>(tabla, CLAVE_PARTIDA_TIPO, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_X, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_Y, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_CRECIMIENTO, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_DESDE_RIEGO, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_CON_SED, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_MADURO, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_COSECHAS_EXTRA, donde),
      leerValor<double>(tabla, CLAVE_PARTIDA_SUERTE, donde)};
}

CofreGuardado FormatoTomlPartida::cofreDe(const toml::table &tabla,
                                          const std::string &donde) {
  return CofreGuardado{
      leerId<IdSector>(tabla, CLAVE_PARTIDA_SECTOR, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_X, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_Y, donde),
      leerLista(tabla, CLAVE_PARTIDA_INVENTARIO, donde, itemDe)};
}

AnimalGuardado FormatoTomlPartida::animalDe(const toml::table &tabla,
                                            const std::string &donde) {
  return AnimalGuardado{
      leerId<AnimalType>(tabla, CLAVE_PARTIDA_TIPO, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_X, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_Y, donde),
      leerValor<bool>(tabla, CLAVE_PARTIDA_LISTO, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_PROGRESO, donde)};
}

DecoracionGuardada FormatoTomlPartida::decoracionDe(const toml::table &tabla,
                                                    const std::string &donde) {
  return DecoracionGuardada{
      leerId<IdSector>(tabla, CLAVE_PARTIDA_SECTOR, donde),
      leerId<FurnitureType>(tabla, CLAVE_PARTIDA_TIPO, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_X, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_Y, donde)};
}

CamaGuardada FormatoTomlPartida::camaDe(const toml::table &tabla,
                                        const std::string &donde) {
  return CamaGuardada{
      leerValor<std::string>(tabla, CLAVE_PARTIDA_DUENIO, donde),
      leerId<IdSector>(tabla, CLAVE_PARTIDA_SECTOR, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_X, donde),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_Y, donde)};
}

JugadorGuardado FormatoTomlPartida::jugadorDe(const toml::table &tabla,
                                              const std::string &donde) {
  return JugadorGuardado{
      leerValor<std::string>(tabla, CLAVE_PARTIDA_NOMBRE, donde),
      outfitDe(tabla, donde),
      leerValor<double>(tabla, CLAVE_PARTIDA_VIDA, donde),
      leerValor<double>(tabla, CLAVE_PARTIDA_ENERGIA, donde),
      leerEntero<int>(tabla, CLAVE_PARTIDA_ORO, donde),
      leerLista(tabla, CLAVE_PARTIDA_INVENTARIO, donde, itemDe)};
}

GranjaGuardada FormatoTomlPartida::granjaDe(const toml::table &raiz) {
  const toml::table &tabla = leerSubtabla(raiz, CLAVE_PARTIDA_GRANJA);
  return GranjaGuardada{
      leerLista(tabla, CLAVE_PARTIDA_ARADAS, CLAVE_PARTIDA_GRANJA, celdaDe),
      leerLista(tabla, CLAVE_PARTIDA_CULTIVOS, CLAVE_PARTIDA_GRANJA, cultivoDe),
      leerLista(tabla, CLAVE_PARTIDA_COFRES, CLAVE_PARTIDA_GRANJA, cofreDe),
      leerLista(tabla, CLAVE_PARTIDA_ANIMALES, CLAVE_PARTIDA_GRANJA, animalDe),
      leerLista(tabla, CLAVE_PARTIDA_DECORACIONES, CLAVE_PARTIDA_GRANJA,
                decoracionDe)};
}

MetaGuardada FormatoTomlPartida::metaDe(const toml::table &tabla,
                                        const std::string &donde) {
  return MetaGuardada{
      metaDesdeId(leerValor<std::string>(tabla, CLAVE_PARTIDA_META, donde)),
      leerEntero<std::size_t>(tabla, CLAVE_PARTIDA_ACTUAL, donde)};
}

SetGuardado FormatoTomlPartida::setDe(const toml::table &tabla,
                                      const std::string &donde) {
  return SetGuardado{
      leerId<SetType>(tabla, CLAVE_PARTIDA_TIPO, donde),
      leerValor<bool>(tabla, CLAVE_PARTIDA_COMPLETO, donde),
      leerValor<bool>(tabla, CLAVE_PARTIDA_PREMIO_COBRADO, donde),
      leerLista(tabla, CLAVE_PARTIDA_METAS, donde, metaDe)};
}
