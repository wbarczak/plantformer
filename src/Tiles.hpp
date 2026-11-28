#pragma once

#include "TileId.hpp"
#include "EnumArray.hpp"
#include "ItemId.hpp"

enum class TileColision : uint8_t{
    Air,
    Solid,
    Hazard,
    Platform,
};

enum class TileBehaviour : uint8_t{
    None,
    Tree,
    Checkpoint,
};

enum class ItemId : uint16_t;

struct Tile{
    TileColision colision{};
    TileBehaviour behaviour{};
    ItemId tree_of;
};

using Tiles = EnumArray<TileId, Tile, TILE_COUNT>;

Tile inline make_tree(ItemId item_id){
    return Tile{.behaviour = TileBehaviour::Tree, .tree_of = item_id};
}

Tiles inline make_tiles(){
    Tiles tiles;

    tiles[TileId::Air] = {};
    tiles[TileId::Dirt].colision = TileColision::Solid;
    tiles[TileId::TreeDirt] = make_tree(ItemId::TileDirt);
    tiles[TileId::Platform].colision = TileColision::Platform;
    tiles[TileId::TreePlatform] = make_tree(ItemId::TilePlatform);
    tiles[TileId::Spike].colision = TileColision::Hazard;
    tiles[TileId::TreeSpike] = make_tree(ItemId::TileSpike);
    tiles[TileId::Checkpoint].behaviour = TileBehaviour::Checkpoint;
    tiles[TileId::TreeCheckpoint] = make_tree(ItemId::TileCheckpoint);

    return tiles;
}