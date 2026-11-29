#ifndef CABIN_SECTOR_H_
#define CABIN_SECTOR_H_

#include "sector.h"
#include "../game_constants.h"

class CabinSector : public Sector {
public:
    explicit CabinSector(IdSector id)
        : Sector(CABIN_DIMENSION_1, CABIN_DIMENSION_2, id,
                 Terrain(true, false, TerrainType::WOOD)) {}
    
};

#endif // CABIN_SECTOR_H_
