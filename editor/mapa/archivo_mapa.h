#ifndef ARCHIVO_MAPA_H_
#define ARCHIVO_MAPA_H_

#include <string>

#include "mapa_editor.h"

class ArchivoMapa {
public:
  explicit ArchivoMapa(std::string ruta);

  void escribir(const MapaEditor &mapa) const;
  MapaEditor cargar() const;

private:
  std::string ruta;
};

#endif // ARCHIVO_MAPA_H_
