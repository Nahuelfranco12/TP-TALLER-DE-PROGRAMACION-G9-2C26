#include "archivo_partida.h"

#include <algorithm>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <system_error>
#include <toml++/toml.hpp>

#include "constantes_persistencia.h"
#include "formato_toml_partida.h"

ArchivoPartida::ArchivoPartida(const std::string &codigo)
    : carpeta(std::filesystem::path(RUTA_PARTIDAS) / codigo) {}

bool ArchivoPartida::existe() const {
  std::error_code error;
  return std::filesystem::exists(carpeta, error);
}

std::string ArchivoPartida::rutaMapa() const {
  return (carpeta / NOMBRE_ARCHIVO_MAPA).string();
}

void ArchivoPartida::copiarMapa(const std::string &rutaMapaOriginal) const {
  crearCarpeta();
  std::error_code error;
  std::filesystem::copy_file(rutaMapaOriginal, rutaMapa(),
                             std::filesystem::copy_options::overwrite_existing,
                             error);
  if (error)
    throw std::runtime_error(ERROR_PARTIDA_COPIAR_MAPA + rutaMapaOriginal);
}

void ArchivoPartida::escribir(const PartidaGuardada &partida) const {
  crearCarpeta();
  std::filesystem::path destino = rutaPartida();
  std::filesystem::path temporal = destino;
  temporal += EXTENSION_ARCHIVO_TEMPORAL;

  std::ofstream archivo(temporal);
  if (!archivo)
    throw std::runtime_error(ERROR_PARTIDA_ESCRIBIR + temporal.string());
  archivo << FormatoTomlPartida::aToml(partida);
  archivo.close();
  if (!archivo)
    throw std::runtime_error(ERROR_PARTIDA_ESCRIBIR + temporal.string());

  std::error_code error;
  std::filesystem::rename(temporal, destino, error);
  if (error)
    throw std::runtime_error(ERROR_PARTIDA_ESCRIBIR + destino.string());
}

PartidaGuardada ArchivoPartida::cargar() const {
  std::string ruta = rutaPartida().string();
  toml::table raiz;
  try {
    raiz = toml::parse_file(ruta);
  } catch (const toml::parse_error &error) {
    throw std::runtime_error(ERROR_PARTIDA_LEER + ruta +
                             SEPARADOR_DETALLE_PARTIDA +
                             std::string(error.description()));
  }
  return FormatoTomlPartida::desdeToml(raiz);
}

void ArchivoPartida::borrar() const {
  std::error_code error;
  std::filesystem::remove_all(carpeta, error);
}

std::vector<PartidaGuardada> ArchivoPartida::listarTodas() {
  std::vector<PartidaGuardada> partidas;
  std::error_code error;
  std::filesystem::directory_iterator carpetas(RUTA_PARTIDAS, error);
  if (error)
    return partidas;
  for (const std::filesystem::directory_entry &entrada : carpetas) {
    if (!entrada.is_directory(error))
      continue;
    try {
      ArchivoPartida archivo(entrada.path().filename().string());
      partidas.push_back(archivo.cargar());
    } catch (const std::exception &e) {
      std::cerr << ERROR_PARTIDA_IGNORADA << entrada.path().string()
                << SEPARADOR_DETALLE_PARTIDA << e.what() << std::endl;
    }
  }
  std::ranges::sort(partidas, {}, &PartidaGuardada::nombre);
  return partidas;
}

std::filesystem::path ArchivoPartida::rutaPartida() const {
  return carpeta / NOMBRE_ARCHIVO_PARTIDA;
}

void ArchivoPartida::crearCarpeta() const {
  std::error_code error;
  std::filesystem::create_directories(carpeta, error);
  if (error)
    throw std::runtime_error(ERROR_PARTIDA_ESCRIBIR + carpeta.string());
}
