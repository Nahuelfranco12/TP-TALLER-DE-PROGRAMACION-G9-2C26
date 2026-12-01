#include "validacion_mapas.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "constantes_mapa.h"
#include "elementos_mapa.h"

ValidadorMapa::ValidadorMapa(const MapaEditor &mapa) : mapa(mapa) {}

template <typename T>
int ValidadorMapa::contarObjetosDeTipo(const MapaZona<T> &zona, T tipo) {
  return static_cast<int>(
      std::ranges::count(zona.objetos(), tipo, &ObjetoColocado<T>::tipo));
}

std::vector<std::string> ValidadorMapa::errores() const {
  std::vector<std::string> encontrados;
  if (mapa.nombre.empty())
    encontrados.push_back(VALIDACION_TEXTO_ERROR_NOMBRE);
  validarGranja(encontrados);
  validarPueblo(encontrados);
  for (std::size_t i = 0; i < mapa.nivelesCaverna.size(); ++i)
    validarNivelCaverna(i, encontrados);
  return encontrados;
}

bool ValidadorMapa::esValido() const { return errores().empty(); }

std::string ValidadorMapa::textoErrores() const {
  std::string texto;
  for (const std::string &error : errores()) {
    if (!texto.empty())
      texto += VALIDACION_SEPARADOR_ERRORES;
    texto += error;
  }
  return texto;
}

int ValidadorMapa::jugadoresMaximos() const { return contarCabanias(); }

int ValidadorMapa::contarCabanias() const {
  return static_cast<int>(std::ranges::count_if(
      mapa.granja.objetos(),
      [](const ObjetoColocado<ElementosGranja> &objeto) {
        return esCabania(objeto.tipo);
      }));
}

void ValidadorMapa::validarGranja(std::vector<std::string> &errores) const {
  if (contarCabanias() < VALIDACION_CABANIAS_MINIMAS)
    errores.push_back(
        mensajeConLugar(VALIDACION_TEXTO_ZONA_GRANJA,
                        VALIDACION_TEXTO_CABANIAS_INICIO +
                            std::to_string(VALIDACION_CABANIAS_MINIMAS) +
                            VALIDACION_TEXTO_CABANIAS_FIN));
  if (contarObjetosDeTipo(mapa.granja, ElementosGranja::SalidaPueblo) == 0)
    errores.push_back(
        mensajeFalta(VALIDACION_TEXTO_ZONA_GRANJA, TEXTO_SALIDA_PUEBLO));
}

void ValidadorMapa::validarPueblo(std::vector<std::string> &errores) const {
  static const std::vector<std::pair<ElementosPueblo, const char *>>
      obligatorios = {
          {ElementosPueblo::NpcMarnie, TEXTO_MARNIE},
          {ElementosPueblo::NpcClint, TEXTO_CLINT},
          {ElementosPueblo::NpcPierre, TEXTO_PIERRE},
          {ElementosPueblo::NpcRobin, TEXTO_ROBIN},
          {ElementosPueblo::CasaMarnie, TEXTO_CASA_MARNIE},
          {ElementosPueblo::CasaClint, TEXTO_CASA_CLINT},
          {ElementosPueblo::CasaPierre, TEXTO_CASA_PIERRE},
          {ElementosPueblo::CasaRobin, TEXTO_CASA_ROBIN},
          {ElementosPueblo::CentroComunitario, TEXTO_CENTRO_COMUNITARIO},
          {ElementosPueblo::SalidaGranja, TEXTO_SALIDA_GRANJA},
          {ElementosPueblo::EntradaMina, TEXTO_ENTRADA_MINA}};
  for (const auto &[tipo, nombre] : obligatorios)
    if (contarObjetosDeTipo(mapa.pueblo, tipo) == 0)
      errores.push_back(mensajeFalta(VALIDACION_TEXTO_ZONA_PUEBLO, nombre));
}

void ValidadorMapa::validarNivelCaverna(
    std::size_t indice, std::vector<std::string> &errores) const {
  const MapaZona<ElementosCaverna> &nivel = mapa.nivelesCaverna[indice];
  std::string lugar = std::string(VALIDACION_TEXTO_ZONA_CAVERNA) +
                      VALIDACION_TEXTO_NIVEL +
                      std::to_string(indice + PRIMER_NIVEL_CAVERNA);
  bool esPrimero = indice == 0;
  bool esUltimo = indice + 1 == mapa.nivelesCaverna.size();
  bool hayPozo = contarObjetosDeTipo(nivel, ElementosCaverna::Pozo) > 0;
  bool hayEscalera = contarObjetosDeTipo(nivel, ElementosCaverna::Escalera) > 0;

  if (contarObjetosDeTipo(nivel, ElementosCaverna::SalidaCaverna) == 0)
    errores.push_back(mensajeFalta(lugar, TEXTO_SALIDA_CAVERNA));

  if (!esUltimo && !hayPozo)
    errores.push_back(mensajeFalta(lugar, TEXTO_POZO));
  if (esUltimo && hayPozo)
    errores.push_back(mensajeSobra(lugar, TEXTO_POZO));

  if (!esPrimero && !hayEscalera)
    errores.push_back(mensajeFalta(lugar, TEXTO_ESCALERA));
  if (esPrimero && hayEscalera)
    errores.push_back(mensajeSobra(lugar, TEXTO_ESCALERA));

  bool escaleraMalUbicada = std::ranges::any_of(
      nivel.objetos(),
      [&nivel](const ObjetoColocado<ElementosCaverna> &objeto) {
        return objeto.tipo == ElementosCaverna::Escalera &&
               !estaEnLaParedDeArriba(nivel, objeto);
      });
  if (escaleraMalUbicada)
    errores.push_back(mensajeConLugar(lugar, VALIDACION_TEXTO_ESCALERA_PARED));
}

bool ValidadorMapa::estaEnLaParedDeArriba(
    const MapaZona<ElementosCaverna> &nivel,
    const ObjetoColocado<ElementosCaverna> &objeto) {
  TamanioEnCeldas tamanio = tamanioEnCeldasDe(objeto.tipo);
  bool enLaFilaDeArriba = objeto.y == 0;
  bool lejosDelExtremoIzquierdo = objeto.x > 0;
  bool lejosDelExtremoDerecho = objeto.x + tamanio.ancho < nivel.ancho();
  return enLaFilaDeArriba && lejosDelExtremoIzquierdo && lejosDelExtremoDerecho;
}

std::string ValidadorMapa::mensajeConLugar(const std::string &lugar,
                                           const std::string &mensaje) {
  return lugar + VALIDACION_TEXTO_SEPARADOR + mensaje;
}

std::string ValidadorMapa::mensajeFalta(const std::string &lugar,
                                        const char *nombre) {
  return mensajeConLugar(lugar, std::string(VALIDACION_TEXTO_FALTA) + nombre);
}

std::string ValidadorMapa::mensajeSobra(const std::string &lugar,
                                        const std::string &elemento) {
  return mensajeConLugar(lugar, VALIDACION_TEXTO_SOBRA + elemento);
}
