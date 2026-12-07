#pragma once

#include "Constants.hpp"
#include "EnumArray.hpp"
#include "Inventory.hpp"
#include "TileId.hpp"
#include "ItemId.hpp"
#include "StackVec.hpp"
#include <initializer_list>

struct Entry{
    ItemId item_id{};
    int32_t weight = 1, min = 1, max = 1;

    Entry static constexpr nothing(int32_t weight){
        return Entry{.weight = weight, .min = 0, .max = 0};
    }

    bool constexpr is_nothing(this const Entry& entry){
        return entry.item_id == ItemId::Air;
    }
};

struct Pool{
    StackVec<Entry, LOOTTABLE_MAX_POOL_ENTRIES> entries;
    int32_t rolls = 1, weights_total{};
};

using Loot = StackVec<ItemStack, LOOTTABLE_MAX_RESULTS>;

struct LootTable{
    StackVec<Pool, LOOTTABLE_MAX_POOLS> pools;

    constexpr LootTable(std::initializer_list<Pool> list){
        auto& ltb = *this;

        ltb.pools = list;
    }

    Loot roll(this const LootTable& ltb);
};

using LootTables = EnumArray<TileId, LootTable, TILE_COUNT>;

LootTables constexpr make_loot_tables(){
    LootTables ltb;

    auto make_tile_loottable = [](ItemId tile, ItemId seed){
        return LootTable{
            Pool{
                .entries{
                    Entry{.item_id = tile},
                    Entry{.item_id = seed,},
                },
                .weights_total = 2,
            },
        };
    };

    auto make_tree_loottable = [](ItemId tile, ItemId seed){
        return LootTable{
            Pool{
                .entries{
                    Entry{.item_id = tile, .min = 2, .max = 5}
                },
                .weights_total = 1,
            },
            Pool{
                .entries{
                    Entry{.item_id = seed},
                    Entry::nothing(1),
                },
                .weights_total = 2,
            },
        };
    };

    ltb[TileId::Air] = {};
    ltb[TileId::Dirt] = make_tile_loottable(ItemId::Dirt, ItemId::SeedDirt);
    ltb[TileId::TreeDirt] = make_tree_loottable(ItemId::Dirt, ItemId::SeedDirt);
    ltb[TileId::WoodenPlatform] = make_tile_loottable(ItemId::WoodenPlatform, ItemId::SeedWoodenPlatform);
    ltb[TileId::TreeWoodenPlatform] = make_tree_loottable(ItemId::WoodenPlatform, ItemId::SeedWoodenPlatform);
    ltb[TileId::IronSpike] = make_tile_loottable(ItemId::IronSpike, ItemId::SeedIronSpike);
    ltb[TileId::TreeIronSpike] = make_tree_loottable(ItemId::IronSpike, ItemId::SeedIronSpike);
    ltb[TileId::FlowerCheckpoint] = make_tile_loottable(ItemId::FlowerCheckpoint, ItemId::SeedFlowerCheckpoint);
    ltb[TileId::TreeFlowerCheckpoint] = make_tree_loottable(ItemId::FlowerCheckpoint, ItemId::SeedFlowerCheckpoint);

    return ltb;
}