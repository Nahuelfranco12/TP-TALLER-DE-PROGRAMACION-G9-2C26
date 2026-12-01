#ifndef CONVERSOR_ITEMS_H_
#define CONVERSOR_ITEMS_H_

#include <memory>
#include <vector>

#include "../game/inventory/item.h"
#include "../game/inventory/item_factory.h"
#include "../world_state.h"
#include "ids_partida.h"
#include "partida_guardada.h"

class ConversorItems {
public:
  static bool esGuardable(const ItemState &item);
  static ItemGuardado guardadoDe(const ItemState &item);
  static std::vector<ItemGuardado>
  guardablesDe(const InventoryState &inventario);
  std::unique_ptr<Item> crear(const ItemGuardado &item) const;

private:
  ItemFactory fabrica;

  static ItemSubtype subtipoDe(const ItemState &item);
  static int subtipoEntero(const ItemSubtype &subtipo);
  static int precioDe(const ClaveItem &clave);
};

#endif // CONVERSOR_ITEMS_H_
