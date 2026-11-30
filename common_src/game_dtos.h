#ifndef DTOS_H_
#define DTOS_H_

#include <cstddef>
#include <cstdint>
#include <list>
#include <map>
#include <string>
#include <vector>

enum class DirectionDto { Up, Down, Left, Right };

enum class TerrainTypeDto {
  DIRT,
  GRASS,
  GROUND,
  WOOD,
  HOUSE,
}; // TODO: en principio puerta es parte del enum (por si se quiere mostrar
   // distinto)

enum TerrainDecorationDto {
  NoneDto,
  Tree1Dto,
  Tree2Dto,
  Tree3Dto,
  TreeRoundedDto,
  TreeBigDto,
  LogDto,
  StumpDto,
  StoneDto,
  StoneGrayDto,
  StoneGrayBigDto,
  WaterDecoDto,
  MailboxRedDto,
  MailboxBlueDto,
  MailBoxGrayDto,
  BlankSignDto,
  BarrelDto,
  SkullDecoDto,
  BoneDto,
  RuinsDto,
  TorchDto,
  CandleDto,
  ShieldDto,
  PitDto,
  LanternOrangeDto,
  LanternBlueDto,
  BenchDto
};
enum DoorTypeDto {
  VillageEntryDto,
  CavernEntryDto,
  CavernExitDto,
  FarmExitDto,
  StairsDto
};
// enum class SectorTypeDto { FARM, VILLAGE, CAVERN, CABIN };
enum class SectorTypeDto { FARM, VILLAGE, CAVERN, CABIN, COMMUNITY_CENTER };

// TODO: revisar para que sea acorde a SDL
enum PlayerHatsDto {
  CAP_HAT,
  FARMER_HAT,
  LEAF_HAT,
  CHEF_HAT,
  CROWN_HAT,
  BOWTIE_HAT
}; // 6

enum PlayerHairsDto {
  CURLY_HAIR,
  STRAIGHT_HAIR,
  STRAIGHT_SHORT_HAIR,
  CURLY_SHORT_HAIR,
  AFRO_HAIR,
  EMO_HAIR
}; // 6

enum PlayerTShirtsDto {
  BLUE_SHIRT,
  WHITE_SHIRT,
  PINK_SHIRT,
  PURPLE_SHIRT,
  GREE_SHIRT
}; // 5

enum PlayerPantsDto {
  JEANS_PANTS,
  SKIRT_PANTS,
  FARMER_PANTS,
  FARMER_SHORT_PANTS
}; // 4

struct PlayerOutfitDto {
  PlayerHatsDto hat;
  PlayerHairsDto hair;
  PlayerTShirtsDto tshirt;
  PlayerPantsDto pants;
};

enum class ItemTypeDto {
  MINERAL_GOLD,
  MINERAL_IRON,
  MINERAL_LAPIZLAZULI,
  MINERAL_COAL,
  SEED,
  CHICKEN_EGG,
  COW_MILK,
  SEED_STRAWBERRY,
  SEED_GREEN_ONION,
  SEED_POTATO,
  SEED_PUMPKIN,
  CROP_STRAWBERRY,
  CROP_GREEN_ONION,
  CROP_POTATO,
  CROP_PUMPKIN,
  ANIMAL_COW,
  ANIMAL_CHICKEN,
  BED,
  CHEST,
  CHAIR,
  TABLE,
  NIGHTSTAND,
  FIREPLACE,
  VASE,
  SOFA,
  CRATE,
  BARREL,
  FLOWER_POT,
  SUNFLOWER,
  WELL,
};

enum class ToolTypeDto { SWORD, PICKAXE, SHOVEL, WATERING_CAN };

enum class BuildingTypeDto {
  CABIN_PLAYER_1,
  CABIN_PLAYER_2,
  CABIN_PLAYER_3,
  CABIN_PLAYER_4,
  CABIN_PLAYER_5,
  SHOP_MARNIE,
  SHOP_CLINT,
  SHOP_PIERRE,
  SHOP_ROBIN,
  COMUNITARY_CENTRE,
};

enum class SectorIdDto {
  FARM,
  VILLAGE,
  CAVERN_LEVEL_1,
  CAVERN_LEVEL_2,
  CAVERN_LEVEL_3,
  CAVERN_LEVEL_4,
  CAVERN_LEVEL_5,
  CAVERN_LEVEL_6,
  CAVERN_LEVEL_7,
  CAVERN_LEVEL_8,
  CAVERN_LEVEL_9,
  CAVERN_LEVEL_10,
  CABIN_PLAYER_1,
  CABIN_PLAYER_2,
  CABIN_PLAYER_3,
  CABIN_PLAYER_4,
  CABIN_PLAYER_5,
  COMMUNITY_CENTER
};

enum class EntityTypeDto {
  PLAYER,
  COW,
  CHICKEN,
  SKELETON,
  ORC,
  VAMPIRE_MALE,
  VAMPIRE_FEMALE,
  TRAP_PINCH,
  TRAP_FLAME,
  SKULL_BLUE,
  SKULL_GREEN,
  MINERAL_GOLD,
  MINERAL_IRON,
  MINERAL_LAPIZLAZULI,
  MINERAL_COAL,
  CROP,
  BED,
  CHEST,
  NPC_PIERRE,
  NPC_CLINT,
  NPC_ROBIN,
  NPC_MARNIE,
  CHAIR,
  TABLE,
  NIGHTSTAND,
  FIREPLACE,
  VASE,
  SOFA,
  CRATE,
  BARREL,
  FLOWER_POT,
  SUNFLOWER,
  WELL,
};

enum class CropTypeDto { STRAWBERRY, GREEN_ONION, POTATO, PUMPKIN };

enum class CropGrowthDto { SEED_STAGE, EARLY_GROWTH, MID_GROWTH, FULL_GROWTH };

enum class CropQualityDto { BASE, GOOD, EXCELENT, INCREDIBLE, PERFECT };

struct MoveDto {
  DirectionDto direction = DirectionDto::Up;
};

struct MineDto {
  DirectionDto direction = DirectionDto::Up;
};

struct CollectDto {
  DirectionDto direction = DirectionDto::Up;
};

struct TillDto {
  DirectionDto direction = DirectionDto::Up;
};

struct WaterDto {
  DirectionDto direction = DirectionDto::Up;
};

struct AttackDto {
  DirectionDto direction = DirectionDto::Up;
};

struct ChatDto {
  std::string text;
};

struct PlaceDto {
  int slotIndex = 0;
  DirectionDto direction = DirectionDto::Up;
};

struct GamePositionDto {
  size_t x = 0;
  size_t y = 0;

  bool operator<(const GamePositionDto &o) const {
    return x != o.x ? x < o.x : y < o.y;
  }
};

struct PlayerLocationDto {
  int id = 0;
  SectorIdDto sector{};
  GamePositionDto position;
  PlayerOutfitDto outfit{};
};

struct PlantDto {
  GamePositionDto target;
  CropTypeDto crop{};
};

struct TileDto {
  TerrainTypeDto type{};
  TerrainDecorationDto decoration{};
  bool transitable{false};
  bool arable{false};
  bool isDoor{false};
  DoorTypeDto doorType = VillageEntryDto;
  bool tilled{false};
};

struct InteractDto {
  GamePositionDto target;
};

struct BuildingDto {
  BuildingTypeDto type{};
  GamePositionDto topLeft;
  size_t width = 0;
  size_t height = 0;
  GamePositionDto door;
  SectorIdDto interior{};
  int ownerId = -1;
};

struct InventorySlotDto {
  int count = 0;
  ItemTypeDto item{};
  CropQualityDto quality{};
};

struct GiftOfferDto {
  int receiverId = 0;
  int slotIndex = 0;
};

struct PendingGiftDto {
  int giverId = 0;
  InventorySlotDto gift{};
};

struct GiftResponseDto {
  bool accept = false;
};

struct InventoryDto {
  size_t ownerId = 0;

  std::list<InventorySlotDto> slots;
  std::list<ToolTypeDto> tools;
};

struct PlayerDto {
  size_t id = 0;

  PlayerOutfitDto outfit{};
  DirectionDto facing{};

  double life = 0.0;
  double energy = 0.0;
  size_t coins = 0;

  ToolTypeDto actualTool{};

  std::list<InventoryDto> inventory;
  PendingGiftDto pendingGift{};
};

struct MineralDto {
  size_t remainingHits;
};

struct CropDto {
  CropTypeDto type{};
  CropGrowthDto growth{};
  bool needsWater{false};
};

struct EnemyDto {
  bool alive = true;
  DirectionDto direction = DirectionDto::Up;
};

struct ChatMessageDto {
  std::string fromName;
  std::string text;
  bool isPrivate = false;
};

struct ChestMoveDto {
  int slotIndex;
  bool toChest;
};

struct RedeemSetDto {
  int setIndex = 0;
  int slotIndex = 0;
  int amount = 1;
};

struct ChestDto {
  bool openedByMe = false;
  std::list<InventorySlotDto> slots;
};

struct BedDto {
  bool sleeping = false;
};

struct DoorDto {
  DoorTypeDto type;
};

struct EntityDto {
  EntityTypeDto type{};
  bool ready = false;   // x ahora solo se usa si es animal
  MineralDto mineral{}; // Solo se usa si es mineral
  CropDto crop{};       // Solo se usa si es cultivo
  EnemyDto enemy{};
  BedDto bed{};
  DoorDto door{};
  ChestDto chest{};
};

struct GameTimeDto {
  size_t hours = 6;
  size_t minutes = 0;
};

struct SetGoalDto {
  int goalId = 0;
  int current = 0;
  int target = 0;
};

struct SetStateDto {
  int type = 0;
  bool completed = false;
  std::vector<SetGoalDto> goals;
};

struct SectorStateDto {
  SectorTypeDto type{};
  size_t width = 0;
  size_t height = 0;

  std::vector<std::vector<TileDto>> sector;
  std::vector<BuildingDto> buildings;
  std::map<GamePositionDto, PlayerDto> players;
  std::map<GamePositionDto, EntityDto> entities;

  GameTimeDto time{};
  size_t dayNumber = 1;
  std::vector<ChatMessageDto> chat;
  bool waitingNewDayConfirmation = false;
  std::vector<PlayerLocationDto> playerLocations;
  std::vector<SetStateDto> sets;
  bool gameFinished = false;
};

struct WorldMapDto {
  std::vector<SectorStateDto> sectors;
};

// TODO: revisar para cuando se necesita mostrar el mapa completo
struct WorldStateDto {
  std::list<SectorStateDto> world;
  std::list<PlayerDto> players;
};

struct MatchInfoDto {
  std::string code;
  std::string name;
  int players = 0;
};

struct MapInfoDto {
  std::string name;
  std::string path;
};

struct SavedCharacterDto {
  std::string name;
  PlayerOutfitDto outfit{};
};

struct SavedMatchInfoDto {
  std::string code;
  std::string name;
  int day = 0;
  bool multiplayer = false;
  std::vector<SavedCharacterDto> characters;
};

enum class LobbyActionDto { Create, List, Join, ListMaps, ListSaved, Resume };

struct LobbyRequestDto {
  LobbyActionDto action = LobbyActionDto::List;

  // Atributos para Creacion de Partida
  std::string match_name;
  std::string map_path;

  // Atributos para Unirse a partida (code lo uso para retomar tambien)
  std::string code;
  std::string player_name;
  PlayerOutfitDto player_outfit{};
};

struct MatchInfo {
  std::string code;
  std::string name;
  int players = 0;
};

enum class LobbyAction { Create, List, Join };

struct LobbyRequest {
  LobbyAction action = LobbyAction::List;
  std::string text;
};

#endif
