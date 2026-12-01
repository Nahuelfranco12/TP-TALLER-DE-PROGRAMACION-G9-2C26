#include "lectura_toml.h"

std::string rutaDelCampo(const std::string &donde, const char *clave) {
  if (donde.empty())
    return clave;
  return donde + SEPARADOR_CAMPO_TOML + clave;
}

const toml::table &leerSubtabla(const toml::table &tabla, const char *clave,
                                std::string_view donde) {
  const toml::table *subtabla = tabla[clave].as_table();
  if (subtabla == nullptr)
    throw std::runtime_error(ERROR_TOML_CAMPO +
                             rutaDelCampo(std::string(donde), clave));
  return *subtabla;
}

const toml::array &leerArray(const toml::table &tabla, const char *clave,
                             std::string_view donde) {
  const toml::array *array = tabla[clave].as_array();
  if (array == nullptr)
    throw std::runtime_error(ERROR_TOML_CAMPO +
                             rutaDelCampo(std::string(donde), clave));
  return *array;
}
