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
    float growth_time{};
};

using Tiles = EnumArray<TileId, Tile, TILE_COUNT>;

Tiles constexpr make_tiles(){
    Tiles tiles;

    tiles[TileId::Air] = {};
    tiles[TileId::Dirt].colision = TileColision::Solid;
    tiles[TileId::TreeDirt] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Platform].colision = TileColision::Platform;
    tiles[TileId::TreePlatform] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Spike]= Tile{.colision = TileColision::Solid, .type = TileType::Hazard};
    tiles[TileId::TreeSpike] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Checkpoint].type = TileType::Checkpoint;
    tiles[TileId::TreeCheckpoint] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };

    return tiles;
}