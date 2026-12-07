#pragma once

#include "TileId.hpp"
#include "EnumArray.hpp"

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
    tiles[TileId::WoodenPlatform].colision = TileColision::Platform;
    tiles[TileId::TreeWoodenPlatform] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::IronSpike]= Tile{.colision = TileColision::Solid, .type = TileType::Hazard};
    tiles[TileId::TreeIronSpike] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::FlowerCheckpoint].type = TileType::Checkpoint;
    tiles[TileId::TreeFlowerCheckpoint] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };

    return tiles;
}