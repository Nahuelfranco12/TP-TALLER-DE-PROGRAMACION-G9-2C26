#ifndef VALIDACION_MAPAS_H_
#define VALIDACION_MAPAS_H_

#include <cstddef>
#include <string>
#include <vector>

#include "mapa_editor.h"

class ValidadorMapa {
public:
  explicit ValidadorMapa(const MapaEditor &mapa);

  std::vector<std::string> errores() const;
  bool esValido() const;
  std::string textoErrores() const;
  int jugadoresMaximos() const;

private:
  const MapaEditor &mapa;

  void validarGranja(std::vector<std::string> &errores) const;
  void validarPueblo(std::vector<std::string> &errores) const;
  void validarNivelCaverna(std::size_t indice,
                           std::vector<std::string> &errores) const;
  int contarCabanias() const;

  template <typename T>
  static int contarObjetosDeTipo(const MapaZona<T> &zona, T tipo);
  static bool
  estaEnLaParedDeArriba(const MapaZona<ElementosCaverna> &nivel,
                        const ObjetoColocado<ElementosCaverna> &objeto);
  static std::string mensajeConLugar(const std::string &lugar,
                                     const std::string &mensaje);
  static std::string mensajeFalta(const std::string &lugar, const char *nombre);
  static std::string mensajeSobra(const std::string &lugar,
                                  const std::string &elemento);
};

#endif // VALIDACION_MAPAS_H_
