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

LootTables make_loot_tables();
LootTableResults roll_loot_table(const LootTable& ltb);