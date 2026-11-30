#include "Tiles.hpp"

Tile static make_tree(ItemId item_id){
    return Tile{.type = TileType::Tree, .tree_of = item_id};
}

Tiles make_tiles(){
    Tiles tiles;

    tiles[TileId::Air] = {};
    tiles[TileId::Dirt].colision = TileColision::Solid;
    tiles[TileId::TreeDirt] = make_tree(ItemId::TileDirt);
    tiles[TileId::Platform].colision = TileColision::Platform;
    tiles[TileId::TreePlatform] = make_tree(ItemId::TilePlatform);
    tiles[TileId::Spike]= Tile{.colision = TileColision::Solid, .type = TileType::Hazard};
    tiles[TileId::TreeSpike] = make_tree(ItemId::TileSpike);
    tiles[TileId::Checkpoint].type = TileType::Checkpoint;
    tiles[TileId::TreeCheckpoint] = make_tree(ItemId::TileCheckpoint);

    return tiles;
}