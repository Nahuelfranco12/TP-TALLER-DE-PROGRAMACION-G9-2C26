#include "formato_toml_mapa.h"

#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>

#include "constantes_mapa.h"
#include "definiciones_elementos.h"
#include "lectura_toml.h"

template <typename T>
toml::array FormatoTomlMapa::objetosComoToml(const MapaZona<T> &zona) {
  toml::array objetos;
  for (const ObjetoColocado<T> &objeto : zona.objetos()) {
    toml::table entrada{{CLAVE_TIPO, idDeElemento(objeto.tipo)},
                        {CLAVE_X, objeto.x},
                        {CLAVE_Y, objeto.y}};
    entrada.is_inline(true);
    objetos.push_back(std::move(entrada));
  }
  return objetos;
}

template <typename T>
toml::table FormatoTomlMapa::zonaComoToml(const MapaZona<T> &zona) {
  return toml::table{{CLAVE_ANCHO, zona.ancho()},
                     {CLAVE_ALTO, zona.alto()},
                     {CLAVE_OBJETOS, objetosComoToml(zona)}};
}

template <typename T>
void FormatoTomlMapa::leerYColocarObjetos(const toml::table &tabla,
                                          MapaZona<T> &zona,
                                          const std::string &donde) {
  const toml::array &objetos = leerArray(tabla, CLAVE_OBJETOS, donde);
  for (const toml::node &nodo : objetos) {
    const toml::table *objeto = nodo.as_table();
    if (objeto == nullptr)
      throw std::runtime_error(TEXTO_ERROR_CAMPO +
                               rutaDelCampo(donde, CLAVE_OBJETOS));
    std::string id = leerValor<std::string>(*objeto, CLAVE_TIPO, donde);
    T tipo = Definiciones<T>::desdeId(id);
    int x = leerEntero<int>(*objeto, CLAVE_X, donde);
    int y = leerEntero<int>(*objeto, CLAVE_Y, donde);
    if (!zona.colocarObjetoEnCelda(tipo, x, y))
      throw std::runtime_error(TEXTO_ERROR_OBJETO + donde + TEXTO_ABRE_ID_MAPA +
                               id + TEXTO_CIERRA_ID_MAPA);
  }
}

template <typename T>
MapaZona<T> FormatoTomlMapa::leerZona(const toml::table &raiz,
                                      const char *clave, Zona tipoZona) {
  const toml::table &tabla = leerSubtabla(raiz, clave);
  MapaZona<T> zona(leerDimensiones(tabla, clave),
                   MapaEditor::terrenoBase(tipoZona));
  leerYColocarObjetos(tabla, zona, clave);
  return zona;
}

toml::table FormatoTomlMapa::aToml(const MapaEditor &mapa) {
  return toml::table{{CLAVE_VERSION, VERSION_ARCHIVO_MAPA},
                     {CLAVE_NOMBRE, mapa.nombre},
                     {CLAVE_GRANJA, zonaComoToml(mapa.granja)},
                     {CLAVE_PUEBLO, zonaComoToml(mapa.pueblo)},
                     {CLAVE_CAVERNA, cavernaComoToml(mapa.nivelesCaverna)}};
}

MapaEditor FormatoTomlMapa::desdeToml(const toml::table &raiz) {
  std::optional<std::int64_t> version =
      raiz[CLAVE_VERSION].value<std::int64_t>();
  if (!version || *version != VERSION_ARCHIVO_MAPA)
    throw std::runtime_error(TEXTO_ERROR_VERSION);

  return MapaEditor{
      leerValor<std::string>(raiz, CLAVE_NOMBRE, {}),
      leerZona<ElementosGranja>(raiz, CLAVE_GRANJA, Zona::Granja),
      leerNivelesCaverna(raiz),
      leerZona<ElementosPueblo>(raiz, CLAVE_PUEBLO, Zona::Pueblo)};
}

toml::table FormatoTomlMapa::cavernaComoToml(
    const std::vector<MapaZona<ElementosCaverna>> &niveles) {
  toml::table caverna{{CLAVE_ANCHO, niveles.front().ancho()},
                      {CLAVE_ALTO, niveles.front().alto()}};
  toml::array listaNiveles;
  for (const MapaZona<ElementosCaverna> &nivel : niveles)
    listaNiveles.push_back(
        toml::table{{CLAVE_OBJETOS, objetosComoToml(nivel)}});
  caverna.insert(CLAVE_NIVELES, std::move(listaNiveles));
  return caverna;
}

Dimensiones FormatoTomlMapa::leerDimensiones(const toml::table &tabla,
                                             const std::string &donde) {
  Dimensiones dimensiones{leerEntero<int>(tabla, CLAVE_ANCHO, donde),
                          leerEntero<int>(tabla, CLAVE_ALTO, donde)};
  if (!sonDimensionesValidas(dimensiones))
    throw std::runtime_error(TEXTO_ERROR_DIMENSIONES + donde);
  return dimensiones;
}

std::vector<MapaZona<ElementosCaverna>>
FormatoTomlMapa::leerNivelesCaverna(const toml::table &raiz) {
  const toml::table &caverna = leerSubtabla(raiz, CLAVE_CAVERNA);
  Dimensiones dimensiones = leerDimensiones(caverna, CLAVE_CAVERNA);
  const toml::array *niveles = caverna[CLAVE_NIVELES].as_array();
  if (niveles == nullptr || niveles->size() != CANTIDAD_NIVELES_CAVERNA)
    throw std::runtime_error(TEXTO_ERROR_NIVELES);

  std::vector<MapaZona<ElementosCaverna>> resultado;
  int numero = PRIMER_NIVEL_CAVERNA;
  for (const toml::node &nodo : *niveles) {
    std::string donde = std::string(CLAVE_CAVERNA) + TEXTO_NIVEL_ARCHIVO +
                        std::to_string(numero);
    const toml::table *tablaNivel = nodo.as_table();
    if (tablaNivel == nullptr)
      throw std::runtime_error(TEXTO_ERROR_CAMPO + donde);
    MapaZona<ElementosCaverna> nivel =
        MapaEditor::nivelCavernaVacio(dimensiones);
    leerYColocarObjetos(*tablaNivel, nivel, donde);
    resultado.push_back(std::move(nivel));
    ++numero;
  }
  return resultado;
}
