#ifndef ARCHIVO_PARTIDA_H_
#define ARCHIVO_PARTIDA_H_

#include <filesystem>
#include <string>
#include <vector>

#include "partida_guardada.h"

class ArchivoPartida {
public:
  explicit ArchivoPartida(const std::string &codigo);

  bool existe() const;
  std::string rutaMapa() const;
  void copiarMapa(const std::string &rutaMapaOriginal) const;
  void escribir(const PartidaGuardada &partida) const;
  PartidaGuardada cargar() const;
  void borrar() const;

  static std::vector<PartidaGuardada> listarTodas();

private:
  std::filesystem::path carpeta;

  std::filesystem::path rutaPartida() const;
  void crearCarpeta() const;
};

#endif // ARCHIVO_PARTIDA_H_
