#ifndef DEFINICIONES_ELEMENTOS_H_
#define DEFINICIONES_ELEMENTOS_H_

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

#include "constantes_mapa.h"
#include "elementos_mapa.h"

struct TamanioEnCeldas {
  int ancho;
  int alto;
};

template <typename T> struct DefinicionElemento {
  T tipo;
  const char *id;
  TamanioEnCeldas tamanio;
  bool unico;
};

template <typename T> class Definiciones {
public:
  static const DefinicionElemento<T> &de(T tipo) {
    const std::vector<DefinicionElemento<T>> &todas = lista();
    auto definicion =
        std::ranges::find(todas, tipo, &DefinicionElemento<T>::tipo);
    if (definicion == todas.end())
      throw std::logic_error(TEXTO_ERROR_SIN_ID);
    return *definicion;
  }

  static T desdeId(const std::string &id) {
    const std::vector<DefinicionElemento<T>> &todas = lista();
    auto definicion =
        std::ranges::find_if(todas, [&id](const DefinicionElemento<T> &otra) {
          return id == otra.id;
        });
    if (definicion == todas.end())
      throw std::runtime_error(TEXTO_ERROR_TIPO + id);
    return definicion->tipo;
  }

private:
  static const std::vector<DefinicionElemento<T>> &lista();
};

template <>
const std::vector<DefinicionElemento<ElementosGranja>> &
Definiciones<ElementosGranja>::lista();
template <>
const std::vector<DefinicionElemento<ElementosCaverna>> &
Definiciones<ElementosCaverna>::lista();
template <>
const std::vector<DefinicionElemento<ElementosPueblo>> &
Definiciones<ElementosPueblo>::lista();

template <typename T> TamanioEnCeldas tamanioEnCeldasDe(T tipo) {
  return Definiciones<T>::de(tipo).tamanio;
}

template <typename T> bool esUnicoEnZona(T tipo) {
  return Definiciones<T>::de(tipo).unico;
}

template <typename T> const char *idDeElemento(T tipo) {
  return Definiciones<T>::de(tipo).id;
}

#endif // DEFINICIONES_ELEMENTOS_H_
