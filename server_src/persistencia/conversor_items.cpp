#include "conversor_items.h"

#include <algorithm>
#include <stdexcept>
#include <utility>
#include <variant>

#include "constantes_persistencia.h"

bool ConversorItems::esGuardable(const ItemState &item) {
  bool esCama = item.type == ItemType::FURNITURE &&
                static_cast<FurnitureType>(item.subtype) == FurnitureType::BED;
  return item.type != ItemType::DECORATION_PRODUCT && !esCama;
}

ItemGuardado ConversorItems::guardadoDe(const ItemState &item) {
  return ItemGuardado{item.type, subtipoDe(item), item.quality, item.count};
}

std::vector<ItemGuardado>
ConversorItems::guardablesDe(const InventoryState &inventario) {
  std::vector<ItemGuardado> guardables;
  for (const ItemState &item : inventario.items)
    if (esGuardable(item))
      guardables.push_back(guardadoDe(item));
  return guardables;
}

std::unique_ptr<Item> ConversorItems::crear(const ItemGuardado &item) const {
  return fabrica.create(item.tipo, subtipoEntero(item.subtipo),
                        precioDe(ClaveItem{item.tipo, item.subtipo}),
                        item.calidad);
}

ItemSubtype ConversorItems::subtipoDe(const ItemState &item) {
  switch (item.type) {
  case ItemType::MINERAL:
    return static_cast<MineralTypes>(item.subtype);
  case ItemType::SEED:
  case ItemType::CROP:
    return static_cast<CropTypes>(item.subtype);
  case ItemType::ANIMAL_PRODUCT:
  case ItemType::ANIMAL:
    return static_cast<AnimalType>(item.subtype);
  case ItemType::FURNITURE:
    return static_cast<FurnitureType>(item.subtype);
  case ItemType::DECORATION_PRODUCT:
    break;
  }
  throw std::logic_error(ERROR_ADAPTADOR_ITEM_SIN_SUBTIPO);
}

int ConversorItems::subtipoEntero(const ItemSubtype &subtipo) {
  return std::visit([](auto valor) { return static_cast<int>(valor); },
                    subtipo);
}

int ConversorItems::precioDe(const ClaveItem &clave) {
  static const std::vector<std::pair<ClaveItem, int>> precios{
      {{ItemType::SEED, CropTypes::STRAWBERRY}, PRICE_SEED},
      {{ItemType::SEED, CropTypes::GREEN_ONION}, PRICE_SEED},
      {{ItemType::SEED, CropTypes::POTATO}, PRICE_SEED},
      {{ItemType::SEED, CropTypes::PUMPKIN}, PRICE_SEED},
      {{ItemType::CROP, CropTypes::STRAWBERRY}, PRICE_STRAWBERRY},
      {{ItemType::CROP, CropTypes::GREEN_ONION}, PRICE_GREEN_ONION},
      {{ItemType::CROP, CropTypes::POTATO}, PRICE_POTATO},
      {{ItemType::CROP, CropTypes::PUMPKIN}, PRICE_PUMPKIN},
      {{ItemType::MINERAL, MineralTypes::GOLD}, PRICE_GOLD},
      {{ItemType::MINERAL, MineralTypes::IRON}, PRICE_IRON},
      {{ItemType::MINERAL, MineralTypes::LAPIZLAZULI}, PRICE_LAPIZLAZULI},
      {{ItemType::MINERAL, MineralTypes::COAL}, PRICE_COAL},
      {{ItemType::ANIMAL_PRODUCT, AnimalType::COW}, PRICE_MILK},
      {{ItemType::ANIMAL_PRODUCT, AnimalType::CHICKEN}, PRICE_EGG},
      {{ItemType::ANIMAL, AnimalType::COW}, PRICE_COW},
      {{ItemType::ANIMAL, AnimalType::CHICKEN}, PRICE_CHICKEN},
      {{ItemType::FURNITURE, FurnitureType::CHEST}, PRICE_CHEST},
      {{ItemType::FURNITURE, FurnitureType::CHAIR}, PRICE_CHAIR},
      {{ItemType::FURNITURE, FurnitureType::TABLE}, PRICE_TABLE},
      {{ItemType::FURNITURE, FurnitureType::NIGHTSTAND}, PRICE_NIGHTSTAND},
      {{ItemType::FURNITURE, FurnitureType::FIREPLACE}, PRICE_FIREPLACE},
      {{ItemType::FURNITURE, FurnitureType::VASE}, PRICE_VASE},
      {{ItemType::FURNITURE, FurnitureType::SOFA}, PRICE_SOFA},
      {{ItemType::FURNITURE, FurnitureType::CRATE}, PRICE_CRATE},
      {{ItemType::FURNITURE, FurnitureType::BARREL}, PRICE_BARREL},
      {{ItemType::FURNITURE, FurnitureType::FLOWER_POT}, PRICE_FLOWER_POT},
      {{ItemType::FURNITURE, FurnitureType::SUNFLOWER}, PRICE_SUNFLOWER},
      {{ItemType::FURNITURE, FurnitureType::WELL}, PRICE_WELL}};
  auto precio =
      std::ranges::find(precios, clave, &std::pair<ClaveItem, int>::first);
  if (precio == precios.end())
    throw std::logic_error(ERROR_ADAPTADOR_ITEM_SIN_PRECIO);
  return precio->second;
}
