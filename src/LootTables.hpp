#pragma once

#include "Constants.hpp"
#include "EnumArray.hpp"
#include "Inventory.hpp"
#include "TileId.hpp"
#include "ItemId.hpp"
#include "StackVector.hpp"

struct Entry{
    ItemId item_id{};
    int32_t weight = 1, min = 1, max = 1;
};

struct Pool{
    StackVector<Entry, LOOTTABLE_MAX_POOL_ENTRIES> entries;
    int32_t rolls = 1, weights_total{};
};

using LootTable = StackVector<Pool, LOOTTABLE_MAX_POOLS>;

using LootTables = EnumArray<TileId, LootTable, TILE_COUNT>;

using LootTableResults = StackVector<ItemStack, LOOTTABLE_MAX_RESULTS>;

void inline pool_calculate_total_weights(Pool& pool){
    pool.weights_total = {};
    for(auto& entry : pool.entries){
        pool.weights_total += entry.weight;
    }
}

LootTable inline make_tile_loottable(ItemId tile, ItemId seed){
    LootTable ltb;

    Pool pool;
    stack_vector_add(pool.entries, Entry{tile});
    stack_vector_add(pool.entries, Entry{seed});

    pool_calculate_total_weights(pool);

    stack_vector_add(ltb, pool);

    return ltb;
}

LootTable inline make_tree_loottable(ItemId tile, ItemId seed){
    LootTable ltb;

    Pool item_pool;
    stack_vector_add(item_pool.entries, Entry{.item_id = tile, .min = 2, .max = 5,});
    pool_calculate_total_weights(item_pool);

    Pool seed_pool;
    stack_vector_add(seed_pool.entries, Entry{seed});
    stack_vector_add(seed_pool.entries, Entry{ItemId::Air});
    pool_calculate_total_weights(seed_pool);

    stack_vector_add(ltb, item_pool);
    stack_vector_add(ltb, seed_pool);

    return ltb;
}

LootTables inline make_loot_tables(){
    LootTables ltb;

    ltb[TileId::Air] = {};
    ltb[TileId::Dirt] = make_tile_loottable(ItemId::TileDirt, ItemId::SeedTileDirt);
    ltb[TileId::TreeDirt] = make_tree_loottable(ItemId::TileDirt, ItemId::SeedTileDirt);
    ltb[TileId::Platform] = make_tile_loottable(ItemId::TilePlatform, ItemId::SeedTilePlatform);
    ltb[TileId::TreePlatform] = make_tree_loottable(ItemId::TilePlatform, ItemId::SeedTilePlatform);
    ltb[TileId::Spike] = make_tile_loottable(ItemId::TileSpike, ItemId::SeedTileSpike);
    ltb[TileId::TreeSpike] = make_tree_loottable(ItemId::TileSpike, ItemId::SeedTileSpike);
    ltb[TileId::Checkpoint] = make_tile_loottable(ItemId::TileCheckpoint, ItemId::SeedTileCheckpoint);
    ltb[TileId::TreeCheckpoint] = make_tree_loottable(ItemId::TileCheckpoint, ItemId::SeedTileCheckpoint);

    for(auto& loot : ltb.data){
        for(auto& pool : loot){
            pool_calculate_total_weights(pool);
        }
    }

    return ltb;
}

LootTableResults roll_loot_table(const LootTable& ltb);