#ifndef FORMATO_TOML_MAPA_H_
#define FORMATO_TOML_MAPA_H_

#include <string>
#include <toml++/toml.hpp>
#include <vector>

#include "mapa_editor.h"

class FormatoTomlMapa {
public:
  static toml::table aToml(const MapaEditor &mapa);
  static MapaEditor desdeToml(const toml::table &raiz);

private:
  template <typename T>
  static toml::array objetosComoToml(const MapaZona<T> &zona);
  template <typename T>
  static toml::table zonaComoToml(const MapaZona<T> &zona);
  static toml::table
  cavernaComoToml(const std::vector<MapaZona<ElementosCaverna>> &niveles);

  static Dimensiones leerDimensiones(const toml::table &tabla,
                                     const std::string &donde);
  template <typename T>
  static void leerYColocarObjetos(const toml::table &tabla, MapaZona<T> &zona,
                                  const std::string &donde);
  template <typename T>
  static MapaZona<T> leerZona(const toml::table &raiz, const char *clave,
                              Zona tipoZona);
  static std::vector<MapaZona<ElementosCaverna>>
  leerNivelesCaverna(const toml::table &raiz);
};

#endif // FORMATO_TOML_MAPA_H_
