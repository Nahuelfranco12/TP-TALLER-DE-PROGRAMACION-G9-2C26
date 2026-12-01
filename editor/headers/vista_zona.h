#ifndef VISTA_ZONA_H_
#define VISTA_ZONA_H_

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPixmap>
#include <functional>
#include <map>

#include "catalogo_elementos.h"
#include "constantes_qt.h"
#include "mapa_editor.h"
#include "sprites.h"

class QMouseEvent;

class VistaZona : public QGraphicsView {
public:
  explicit VistaZona(QWidget *parent = nullptr);

  template <typename TipoObjeto>
  void dibujarZona(const MapaZona<TipoObjeto> &zona);
  void limpiarEscena();
  void setAccionAlClickearCelda(
      std::function<void(int, int, Qt::MouseButton)> accion);

protected:
  void mousePressEvent(QMouseEvent *evento) override;

private:
  QGraphicsScene *escena;
  std::function<void(int, int, Qt::MouseButton)> accionAlClickear;
  std::map<Terreno, QPixmap> tilesCargados;
  std::map<int, QPixmap> spritesCargados;

  QPixmap cargarImagenDeTerreno(Terreno terreno) const;
  const QPixmap &tileDe(Terreno terreno);
  template <typename TipoObjeto> const QPixmap &spriteDe(TipoObjeto tipo);
  void dibujarLineasCuadricula(int ancho, int alto);
  template <typename TipoObjeto>
  void dibujarObjetoColocado(const ObjetoColocado<TipoObjeto> &objeto);
};

inline const QPixmap &VistaZona::tileDe(Terreno terreno) {
  auto tile = tilesCargados.find(terreno);
  if (tile == tilesCargados.end())
    tile = tilesCargados.emplace(terreno, cargarImagenDeTerreno(terreno)).first;
  return tile->second;
}

template <typename TipoObjeto>
const QPixmap &VistaZona::spriteDe(TipoObjeto tipo) {
  int clave = static_cast<int>(tipo);
  auto sprite = spritesCargados.find(clave);
  if (sprite != spritesCargados.end())
    return sprite->second;

  TamanioEnCeldas tamanio = tamanioEnCeldasDe(tipo);
  int ancho = tamanio.ancho * TAMANIO_CELDA_MAPA;
  int alto = tamanio.alto * TAMANIO_CELDA_MAPA;
  QPixmap imagen;
  const auto *info = buscarInfoElemento(tipo);
  if (info == nullptr)
    imagen = cargarSpriteTratado("", Recorte{}, TEXTO_DESCONOCIDO, ancho, alto);
  else
    imagen = cargarSpriteTratado(info->rutaSprite, info->recorte,
                                 QString::fromUtf8(info->nombre), ancho, alto);
  return spritesCargados.emplace(clave, imagen).first->second;
}

template <typename TipoObjeto>
void VistaZona::dibujarZona(const MapaZona<TipoObjeto> &zona) {
  limpiarEscena();
  for (int y = 0; y < zona.alto(); ++y)
    for (int x = 0; x < zona.ancho(); ++x)
      escena->addPixmap(tileDe(zona.terrenoEnCelda(x, y)))
          ->setPos(x * TAMANIO_CELDA_MAPA, y * TAMANIO_CELDA_MAPA);
  dibujarLineasCuadricula(zona.ancho(), zona.alto());
  for (const auto &objeto : zona.objetos())
    dibujarObjetoColocado(objeto);
  escena->setSceneRect(0, 0, zona.ancho() * TAMANIO_CELDA_MAPA,
                       zona.alto() * TAMANIO_CELDA_MAPA);
}

template <typename TipoObjeto>
void VistaZona::dibujarObjetoColocado(
    const ObjetoColocado<TipoObjeto> &objeto) {
  TamanioEnCeldas tamanio = tamanioEnCeldasDe(objeto.tipo);
  const QPixmap &imagen = spriteDe(objeto.tipo);
  int x = objeto.x * TAMANIO_CELDA_MAPA +
          (tamanio.ancho * TAMANIO_CELDA_MAPA - imagen.width()) / 2;
  int y = objeto.y * TAMANIO_CELDA_MAPA +
          (tamanio.alto * TAMANIO_CELDA_MAPA - imagen.height());
  escena->addPixmap(imagen)->setPos(x, y);
}

#endif // VISTA_ZONA_H_
