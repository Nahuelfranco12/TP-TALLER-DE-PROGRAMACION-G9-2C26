#include "archivo_mapa.h"

#include <fstream>
#include <stdexcept>
#include <toml++/toml.hpp>
#include <utility>

#include "constantes_mapa.h"
#include "formato_toml_mapa.h"

ArchivoMapa::ArchivoMapa(std::string ruta) : ruta(std::move(ruta)) {}

void ArchivoMapa::escribir(const MapaEditor &mapa) const {
  std::ofstream archivo(ruta);
  if (!archivo)
    throw std::runtime_error(TEXTO_ERROR_ESCRIBIR + ruta);
  archivo << FormatoTomlMapa::aToml(mapa) << FIN_ARCHIVO_MAPA;
  if (!archivo)
    throw std::runtime_error(TEXTO_ERROR_ESCRIBIR + ruta);
}

MapaEditor ArchivoMapa::cargar() const {
  toml::table raiz;
  try {
    raiz = toml::parse_file(ruta);
  } catch (const toml::parse_error &error) {
    throw std::runtime_error(TEXTO_ERROR_LEER + ruta + SEPARADOR_DETALLE_MAPA +
                             std::string(error.description()));
  }
  return FormatoTomlMapa::desdeToml(raiz);
}
