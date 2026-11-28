#pragma once

#include <cstdlib>
#include <cstdint>

enum class ItemId : uint16_t{
    Air,
    TileDirt,
    SeedTileDirt,
    TilePlatform,
    SeedTilePlatform,
    TileSpike,
    SeedTileSpike,
    TileCheckpoint,
    SeedTileCheckpoint,
};