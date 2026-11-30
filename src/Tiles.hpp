#pragma once

#include "TileId.hpp"
#include "EnumArray.hpp"
#include "ItemId.hpp"

enum class TileColision : uint8_t{
    Air,
    Solid,
    Platform,
};

enum class TileType : uint8_t{
    None,
    Tree,
    Hazard,
    Checkpoint,
};

enum class ItemId : uint16_t;

struct Tile{
    TileColision colision{};
    TileType type{};
    ItemId tree_of;
};

using Tiles = EnumArray<TileId, Tile, TILE_COUNT>;

Tiles make_tiles();