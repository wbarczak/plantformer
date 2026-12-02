#pragma once

#include "Constants.hpp"
#include "EnumArray.hpp"
#include "Inventory.hpp"
#include "TileId.hpp"
#include "ItemId.hpp"
#include "StackVec.hpp"

struct Entry{
    ItemId item_id{};
    int32_t weight = 1, min = 1, max = 1;
};

struct Pool{
    StackVec<Entry, LOOTTABLE_MAX_POOL_ENTRIES> entries;
    int32_t rolls = 1, weights_total{};
};

using LootTable = StackVec<Pool, LOOTTABLE_MAX_POOLS>;

using LootTables = EnumArray<TileId, LootTable, TILE_COUNT>;

using LootTableResults = StackVec<ItemStack, LOOTTABLE_MAX_RESULTS>;

LootTableResults roll_loot_table(const LootTable& ltb);

void constexpr pool_fix(Pool& pool){
    pool.weights_total = {};
    for(auto& entry : pool.entries){
        if(entry.item_id == ItemId::Air){
            entry.min = 0;
            entry.max = 0;
        }
        pool.weights_total += entry.weight;
    }
}

LootTable constexpr make_tile_loottable(ItemId tile, ItemId seed){
    LootTable ltb;

    Pool pool;
    pool.entries.add(Entry{tile});
    pool.entries.add(Entry{seed});

    pool_fix(pool);

    ltb.add(pool);

    return ltb;
}

LootTable constexpr make_tree_loottable(ItemId tile, ItemId seed){
    LootTable ltb;

    Pool item_pool;
    item_pool.entries.add(Entry{.item_id = tile, .min = 2, .max = 5,});
    pool_fix(item_pool);

    Pool seed_pool;
    seed_pool.entries.add(Entry{seed});
    seed_pool.entries.add(Entry{ItemId::Air});
    pool_fix(seed_pool);

    ltb.add(item_pool);
    ltb.add(seed_pool);

    return ltb;
}

LootTables constexpr make_loot_tables(){
    LootTables ltb;

    ltb[TileId::Air] = {};
    ltb[TileId::Dirt] = make_tile_loottable(ItemId::Dirt, ItemId::SeedDirt);
    ltb[TileId::TreeDirt] = make_tree_loottable(ItemId::Dirt, ItemId::SeedDirt);
    ltb[TileId::Platform] = make_tile_loottable(ItemId::Platform, ItemId::SeedPlatform);
    ltb[TileId::TreePlatform] = make_tree_loottable(ItemId::Platform, ItemId::SeedPlatform);
    ltb[TileId::Spike] = make_tile_loottable(ItemId::Spike, ItemId::SeedSpike);
    ltb[TileId::TreeSpike] = make_tree_loottable(ItemId::Spike, ItemId::SeedSpike);
    ltb[TileId::Checkpoint] = make_tile_loottable(ItemId::Checkpoint, ItemId::SeedCheckpoint);
    ltb[TileId::TreeCheckpoint] = make_tree_loottable(ItemId::Checkpoint, ItemId::SeedCheckpoint);

    for(auto& loot : ltb.data){
        for(auto& pool : loot){
            pool_fix(pool);
        }
    }

    return ltb;
}