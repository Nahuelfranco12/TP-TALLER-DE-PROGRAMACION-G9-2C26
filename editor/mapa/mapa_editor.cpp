#include "mapa_editor.h"

#include <utility>
#include <vector>

MapaEditor MapaEditor::vacio() {
  std::vector<MapaZona<ElementosCaverna>> niveles(
      CANTIDAD_NIVELES_CAVERNA, nivelCavernaVacio(Dimensiones{}));
  return MapaEditor{
      "", MapaZona<ElementosGranja>(Dimensiones{}, terrenoBase(Zona::Granja)),
      std::move(niveles),
      MapaZona<ElementosPueblo>(Dimensiones{}, terrenoBase(Zona::Pueblo))};
}

Terreno MapaEditor::terrenoBase(Zona zona) {
  switch (zona) {
  case Zona::Granja:
    return Terreno::Pasto;
  case Zona::Caverna:
    return Terreno::PisoCaverna;
  case Zona::Pueblo:
    return Terreno::PisoPueblo;
  }
  return Terreno::Pasto;
}

MapaZona<ElementosCaverna>
MapaEditor::nivelCavernaVacio(Dimensiones dimensiones) {
  MapaZona<ElementosCaverna> nivel(dimensiones, terrenoBase(Zona::Caverna));
  pintarBordeDeZona(nivel, Terreno::Pared);
  return nivel;
}

Dimensiones MapaEditor::dimensionesDe(Zona zona) const {
  switch (zona) {
  case Zona::Granja:
    return granja.tamanio();
  case Zona::Caverna:
    return nivelesCaverna.front().tamanio();
  case Zona::Pueblo:
    return pueblo.tamanio();
  }
  return Dimensiones{};
}

void MapaEditor::redimensionar(Zona zona, Dimensiones nuevas) {
  if (!sonDimensionesValidas(nuevas))
    throw std::invalid_argument(TEXTO_ERROR_DIMENSIONES_ZONA);
  switch (zona) {
  case Zona::Granja:
    granja.redimensionarZona(nuevas);
    break;
  case Zona::Caverna:
    for (MapaZona<ElementosCaverna> &nivel : nivelesCaverna) {
      pintarBordeDeZona(nivel, terrenoBase(Zona::Caverna));
      nivel.redimensionarZona(nuevas);
      pintarBordeDeZona(nivel, Terreno::Pared);
    }
    break;
  case Zona::Pueblo:
    pueblo.redimensionarZona(nuevas);
    break;
  }
}
