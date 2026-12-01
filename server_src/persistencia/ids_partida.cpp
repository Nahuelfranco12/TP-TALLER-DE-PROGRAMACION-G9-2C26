#include "ids_partida.h"

#include <algorithm>

#include "constantes_persistencia.h"

const TablaIds<CropTypes> &tablaIds(CropTypes) {
  static const TablaIds<CropTypes> tabla = {
      {CropTypes::STRAWBERRY, ID_CULTIVO_FRUTILLA},
      {CropTypes::GREEN_ONION, ID_CULTIVO_CEBOLLA_DE_VERDEO},
      {CropTypes::POTATO, ID_CULTIVO_PAPA},
      {CropTypes::PUMPKIN, ID_CULTIVO_CALABAZA}};
  return tabla;
}

const TablaIds<CropQuality> &tablaIds(CropQuality) {
  static const TablaIds<CropQuality> tabla = {
      {CropQuality::BASE, ID_CALIDAD_BASE},
      {CropQuality::GOOD, ID_CALIDAD_BUENA},
      {CropQuality::EXCELENT, ID_CALIDAD_EXCELENTE},
      {CropQuality::INCREDIBLE, ID_CALIDAD_INCREIBLE},
      {CropQuality::PERFECT, ID_CALIDAD_PERFECTA}};
  return tabla;
}

const TablaIds<AnimalType> &tablaIds(AnimalType) {
  static const TablaIds<AnimalType> tabla = {
      {AnimalType::COW, ID_ITEM_VACA}, {AnimalType::CHICKEN, ID_ITEM_GALLINA}};
  return tabla;
}

const TablaIds<FurnitureType> &tablaIds(FurnitureType) {
  static const TablaIds<FurnitureType> tabla = {
      {FurnitureType::CHAIR, ID_ITEM_SILLA},
      {FurnitureType::TABLE, ID_ITEM_MESA},
      {FurnitureType::NIGHTSTAND, ID_ITEM_MESA_DE_LUZ},
      {FurnitureType::FIREPLACE, ID_ITEM_CHIMENEA},
      {FurnitureType::VASE, ID_ITEM_JARRON},
      {FurnitureType::SOFA, ID_ITEM_SILLON},
      {FurnitureType::CRATE, ID_ITEM_CAJON},
      {FurnitureType::BARREL, ID_ITEM_BARRIL},
      {FurnitureType::FLOWER_POT, ID_ITEM_MACETA},
      {FurnitureType::SUNFLOWER, ID_ITEM_GIRASOL},
      {FurnitureType::WELL, ID_ITEM_ALJIBE}};
  return tabla;
}

const TablaIds<ClaveItem> &tablaIds(ClaveItem) {
  static const TablaIds<ClaveItem> tabla = {
      {{ItemType::MINERAL, MineralTypes::GOLD}, ID_MINERAL_ORO},
      {{ItemType::MINERAL, MineralTypes::IRON}, ID_MINERAL_PLATA},
      {{ItemType::MINERAL, MineralTypes::LAPIZLAZULI}, ID_MINERAL_LAPISLAZULI},
      {{ItemType::MINERAL, MineralTypes::COAL}, ID_MINERAL_CARBON},
      {{ItemType::SEED, CropTypes::STRAWBERRY}, ID_ITEM_SEMILLA_FRUTILLA},
      {{ItemType::SEED, CropTypes::GREEN_ONION},
       ID_ITEM_SEMILLA_CEBOLLA_DE_VERDEO},
      {{ItemType::SEED, CropTypes::POTATO}, ID_ITEM_SEMILLA_PAPA},
      {{ItemType::SEED, CropTypes::PUMPKIN}, ID_ITEM_SEMILLA_CALABAZA},
      {{ItemType::CROP, CropTypes::STRAWBERRY}, ID_CULTIVO_FRUTILLA},
      {{ItemType::CROP, CropTypes::GREEN_ONION}, ID_CULTIVO_CEBOLLA_DE_VERDEO},
      {{ItemType::CROP, CropTypes::POTATO}, ID_CULTIVO_PAPA},
      {{ItemType::CROP, CropTypes::PUMPKIN}, ID_CULTIVO_CALABAZA},
      {{ItemType::ANIMAL_PRODUCT, AnimalType::COW}, ID_ITEM_LECHE},
      {{ItemType::ANIMAL_PRODUCT, AnimalType::CHICKEN}, ID_ITEM_HUEVO},
      {{ItemType::ANIMAL, AnimalType::COW}, ID_ITEM_VACA},
      {{ItemType::ANIMAL, AnimalType::CHICKEN}, ID_ITEM_GALLINA},
      {{ItemType::FURNITURE, FurnitureType::CHEST}, ID_ITEM_COFRE},
      {{ItemType::FURNITURE, FurnitureType::CHAIR}, ID_ITEM_SILLA},
      {{ItemType::FURNITURE, FurnitureType::TABLE}, ID_ITEM_MESA},
      {{ItemType::FURNITURE, FurnitureType::NIGHTSTAND}, ID_ITEM_MESA_DE_LUZ},
      {{ItemType::FURNITURE, FurnitureType::FIREPLACE}, ID_ITEM_CHIMENEA},
      {{ItemType::FURNITURE, FurnitureType::VASE}, ID_ITEM_JARRON},
      {{ItemType::FURNITURE, FurnitureType::SOFA}, ID_ITEM_SILLON},
      {{ItemType::FURNITURE, FurnitureType::CRATE}, ID_ITEM_CAJON},
      {{ItemType::FURNITURE, FurnitureType::BARREL}, ID_ITEM_BARRIL},
      {{ItemType::FURNITURE, FurnitureType::FLOWER_POT}, ID_ITEM_MACETA},
      {{ItemType::FURNITURE, FurnitureType::SUNFLOWER}, ID_ITEM_GIRASOL},
      {{ItemType::FURNITURE, FurnitureType::WELL}, ID_ITEM_ALJIBE}};
  return tabla;
}

const TablaIds<IdSector> &tablaIds(IdSector) {
  static const TablaIds<IdSector> tabla = {
      {IdSector::FARM, ID_SECTOR_GRANJA},
      {IdSector::VILLAGE, ID_SECTOR_PUEBLO},
      {IdSector::CAVERN_LEVEL_1, ID_SECTOR_CAVERNA_1},
      {IdSector::CAVERN_LEVEL_2, ID_SECTOR_CAVERNA_2},
      {IdSector::CAVERN_LEVEL_3, ID_SECTOR_CAVERNA_3},
      {IdSector::CAVERN_LEVEL_4, ID_SECTOR_CAVERNA_4},
      {IdSector::CAVERN_LEVEL_5, ID_SECTOR_CAVERNA_5},
      {IdSector::CAVERN_LEVEL_6, ID_SECTOR_CAVERNA_6},
      {IdSector::CAVERN_LEVEL_7, ID_SECTOR_CAVERNA_7},
      {IdSector::CAVERN_LEVEL_8, ID_SECTOR_CAVERNA_8},
      {IdSector::CAVERN_LEVEL_9, ID_SECTOR_CAVERNA_9},
      {IdSector::CAVERN_LEVEL_10, ID_SECTOR_CAVERNA_10},
      {IdSector::CABIN_PLAYER_1, ID_SECTOR_CABANIA_1},
      {IdSector::CABIN_PLAYER_2, ID_SECTOR_CABANIA_2},
      {IdSector::CABIN_PLAYER_3, ID_SECTOR_CABANIA_3},
      {IdSector::CABIN_PLAYER_4, ID_SECTOR_CABANIA_4},
      {IdSector::CABIN_PLAYER_5, ID_SECTOR_CABANIA_5},
      {IdSector::COMMUNITY_CENTER, ID_SECTOR_CENTRO_COMUNITARIO}};
  return tabla;
}

const TablaIds<MineralTypes> &tablaIds(MineralTypes) {
  static const TablaIds<MineralTypes> tabla = {
      {MineralTypes::GOLD, ID_MINERAL_ORO},
      {MineralTypes::IRON, ID_MINERAL_PLATA},
      {MineralTypes::LAPIZLAZULI, ID_MINERAL_LAPISLAZULI},
      {MineralTypes::COAL, ID_MINERAL_CARBON}};
  return tabla;
}

const TablaIds<MoneyType> &tablaIds(MoneyType) {
  static const TablaIds<MoneyType> tabla = {{MoneyType::GOLD, ID_META_MONEDAS}};
  return tabla;
}

const TablaIds<SetType> &tablaIds(SetType) {
  static const TablaIds<SetType> tabla = {{SetType::CROP, ID_SET_CULTIVOS},
                                          {SetType::METAL, ID_SET_METALES},
                                          {SetType::ANIMAL, ID_SET_ANIMALES},
                                          {SetType::FIGHT, ID_SET_PELEA},
                                          {SetType::MONEY, ID_SET_DINERO}};
  return tabla;
}

namespace {
template <typename T> bool buscarMeta(const std::string &id, IdMeta &meta) {
  const TablaIds<T> &tabla = tablaIds(T{});
  auto encontrado = std::ranges::find_if(
      tabla, [&id](const std::pair<T, const char *> &par) {
        return id == par.second;
      });
  if (encontrado == tabla.end())
    return false;
  meta = encontrado->first;
  return true;
}
} // namespace

IdMeta metaDesdeId(const std::string &id) {
  IdMeta meta;
  if (buscarMeta<CropTypes>(id, meta) || buscarMeta<MineralTypes>(id, meta) ||
      buscarMeta<AnimalType>(id, meta) || buscarMeta<MoneyType>(id, meta))
    return meta;
  throw std::runtime_error(ERROR_PARTIDA_TIPO + id);
}
