#pragma once

#include <array>
#include <random>

#include "EnumArray.hpp"
#include "Inventory.hpp"
#include "TileId.hpp"
#include "ItemId.hpp"

struct Chances{
    ItemId item{};
    int32_t weight{};
    int32_t min{};
    int32_t max{};
};

struct LootTable{
    std::array<Chances, 10> chances;
    int32_t rolls = 1;
    int32_t weights_total{};
};

using LootTables = EnumArray<TileId, LootTable, TILE_COUNT>;

LootTable inline make_tile_loottable(ItemId tile, ItemId seed){
    return LootTable{{Chances{tile, 1, 1, 1}, Chances{seed, 1, 1, 1}}};
}

LootTable inline make_tree_loottable(ItemId tile, ItemId seed){
    return LootTable{{Chances{tile, 5, 1, 1}, Chances{seed, 1, 1, 1}}};
}

LootTables inline make_loottables(){
    LootTables ltb;

    ltb.data.fill({});

    ltb[TileId::Air] = {};
    ltb[TileId::Dirt] = make_tile_loottable(ItemId::TileDirt, ItemId::SeedTileDirt);
    ltb[TileId::TreeDirt] = make_tree_loottable(ItemId::TileDirt, ItemId::SeedTileDirt);
    ltb[TileId::Platform] = make_tile_loottable(ItemId::TilePlatform, ItemId::SeedTilePlatform);
    ltb[TileId::TreePlatform] = make_tree_loottable(ItemId::TilePlatform, ItemId::SeedTilePlatform);
    ltb[TileId::Spike] = make_tile_loottable(ItemId::TileSpike, ItemId::SeedTileSpike);
    ltb[TileId::TreeSpike] = make_tile_loottable(ItemId::TileSpike, ItemId::SeedTileSpike);
    ltb[TileId::Checkpoint] = make_tile_loottable(ItemId::TileCheckpoint, ItemId::SeedTileCheckpoint);
    ltb[TileId::TreeCheckpoint] = make_tile_loottable(ItemId::TileCheckpoint, ItemId::SeedTileCheckpoint);

    for(auto& loot : ltb.data){
        for(auto& chances : loot.chances){
            loot.weights_total += chances.weight;
        }
    }

    return ltb;
}

ItemStack roll_loottable(const LootTable& ltb);