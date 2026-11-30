#include "Tiles.hpp"

Tile static make_tree(ItemId item_id){
    return Tile{.type = TileType::Tree, .tree_of = item_id};
}

Tiles make_tiles(){
    Tiles tiles;

    tiles[TileId::Air] = {};
    tiles[TileId::Dirt].colision = TileColision::Solid;
    tiles[TileId::TreeDirt] = make_tree(ItemId::Dirt);
    tiles[TileId::Platform].colision = TileColision::Platform;
    tiles[TileId::TreePlatform] = make_tree(ItemId::Platform);
    tiles[TileId::Spike]= Tile{.colision = TileColision::Solid, .type = TileType::Hazard};
    tiles[TileId::TreeSpike] = make_tree(ItemId::Spike);
    tiles[TileId::Checkpoint].type = TileType::Checkpoint;
    tiles[TileId::TreeCheckpoint] = make_tree(ItemId::Checkpoint);

    return tiles;
}