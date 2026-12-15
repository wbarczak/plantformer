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
    ltb[TileId::BlackBlock] = make_tile_loottable(ItemId::BlackBlock, ItemId::SeedBlackBlock);
    ltb[TileId::TreeBlackBlock] = make_tree_loottable(ItemId::BlackBlock, ItemId::SeedBlackBlock);
    ltb[TileId::DarkBlueBlock] = make_tile_loottable(ItemId::DarkBlueBlock, ItemId::SeedDarkBlueBlock);
    ltb[TileId::TreeDarkBlueBlock] = make_tree_loottable(ItemId::DarkBlueBlock, ItemId::SeedDarkBlueBlock);
    ltb[TileId::DarkGreenBlock] = make_tile_loottable(ItemId::DarkGreenBlock, ItemId::SeedDarkGreenBlock);
    ltb[TileId::TreeDarkGreenBlock] = make_tree_loottable(ItemId::DarkGreenBlock, ItemId::SeedDarkGreenBlock);
    ltb[TileId::TurquoiseBlock] = make_tile_loottable(ItemId::TurquoiseBlock, ItemId::SeedTurquoiseBlock);
    ltb[TileId::TreeTurquoiseBlock] = make_tree_loottable(ItemId::TurquoiseBlock, ItemId::SeedTurquoiseBlock);
    ltb[TileId::DarkRedBlock] = make_tile_loottable(ItemId::DarkRedBlock, ItemId::SeedDarkRedBlock);
    ltb[TileId::TreeDarkRedBlock] = make_tree_loottable(ItemId::DarkRedBlock, ItemId::SeedDarkRedBlock);
    ltb[TileId::PurpleBlock] = make_tile_loottable(ItemId::PurpleBlock, ItemId::SeedPurpleBlock);
    ltb[TileId::TreePurpleBlock] = make_tree_loottable(ItemId::PurpleBlock, ItemId::SeedPurpleBlock);
    ltb[TileId::OrangeBlock] = make_tile_loottable(ItemId::OrangeBlock, ItemId::SeedOrangeBlock);
    ltb[TileId::TreeOrangeBlock] = make_tree_loottable(ItemId::OrangeBlock, ItemId::SeedOrangeBlock);
    ltb[TileId::GrayBlock] = make_tile_loottable(ItemId::GrayBlock, ItemId::SeedGrayBlock);
    ltb[TileId::TreeGrayBlock] = make_tree_loottable(ItemId::GrayBlock, ItemId::SeedGrayBlock);
    ltb[TileId::LilacBlock] = make_tile_loottable(ItemId::LilacBlock, ItemId::SeedLilacBlock);
    ltb[TileId::TreeLilacBlock] = make_tree_loottable(ItemId::LilacBlock, ItemId::SeedLilacBlock);
    ltb[TileId::BlueBlock] = make_tile_loottable(ItemId::BlueBlock, ItemId::SeedBlueBlock);
    ltb[TileId::TreeBlueBlock] = make_tree_loottable(ItemId::BlueBlock, ItemId::SeedBlueBlock);
    ltb[TileId::GreenBlock] = make_tile_loottable(ItemId::GreenBlock, ItemId::SeedGreenBlock);
    ltb[TileId::TreeGreenBlock] = make_tree_loottable(ItemId::GreenBlock, ItemId::SeedGreenBlock);
    ltb[TileId::CyanBlock] = make_tile_loottable(ItemId::CyanBlock, ItemId::SeedCyanBlock);
    ltb[TileId::TreeCyanBlock] = make_tree_loottable(ItemId::CyanBlock, ItemId::SeedCyanBlock);
    ltb[TileId::RedBlock] = make_tile_loottable(ItemId::RedBlock, ItemId::SeedRedBlock);
    ltb[TileId::TreeRedBlock] = make_tree_loottable(ItemId::RedBlock, ItemId::SeedRedBlock);
    ltb[TileId::PinkBlock] = make_tile_loottable(ItemId::PinkBlock, ItemId::SeedPinkBlock);
    ltb[TileId::TreePinkBlock] = make_tree_loottable(ItemId::PinkBlock, ItemId::SeedPinkBlock);
    ltb[TileId::YellowBlock] = make_tile_loottable(ItemId::YellowBlock, ItemId::SeedYellowBlock);
    ltb[TileId::TreeYellowBlock] = make_tree_loottable(ItemId::YellowBlock, ItemId::SeedYellowBlock);
    ltb[TileId::WhiteBlock] = make_tile_loottable(ItemId::WhiteBlock, ItemId::SeedWhiteBlock);
    ltb[TileId::TreeWhiteBlock] = make_tree_loottable(ItemId::WhiteBlock, ItemId::SeedWhiteBlock);
    ltb[TileId::Foliage] = make_tile_loottable(ItemId::Foliage, ItemId::SeedFoliage);
    ltb[TileId::TreeFoliage] = make_tree_loottable(ItemId::Foliage, ItemId::SeedFoliage);
    ltb[TileId::Log] = make_tile_loottable(ItemId::Log, ItemId::SeedLog);
    ltb[TileId::TreeLog] = make_tree_loottable(ItemId::Log, ItemId::SeedLog);
    ltb[TileId::Grass] = make_tile_loottable(ItemId::Grass, ItemId::SeedGrass);
    ltb[TileId::TreeGrass] = make_tree_loottable(ItemId::Grass, ItemId::SeedGrass);
    ltb[TileId::Stone] = make_tile_loottable(ItemId::Stone, ItemId::SeedStone);
    ltb[TileId::TreeStone] = make_tree_loottable(ItemId::Stone, ItemId::SeedStone);
    ltb[TileId::Rose] = make_tile_loottable(ItemId::Rose, ItemId::SeedRose);
    ltb[TileId::TreeRose] = make_tree_loottable(ItemId::Rose, ItemId::SeedRose);
    ltb[TileId::Daisy] = make_tile_loottable(ItemId::Daisy, ItemId::SeedDaisy);
    ltb[TileId::TreeDaisy] = make_tree_loottable(ItemId::Daisy, ItemId::SeedDaisy);
    ltb[TileId::Wood] = make_tile_loottable(ItemId::Wood, ItemId::SeedWood);
    ltb[TileId::TreeWood] = make_tree_loottable(ItemId::Wood, ItemId::SeedWood);
    ltb[TileId::Brick] = make_tile_loottable(ItemId::Brick, ItemId::SeedBrick);
    ltb[TileId::TreeBrick] = make_tree_loottable(ItemId::Brick, ItemId::SeedBrick);
    ltb[TileId::Sunflower] = make_tile_loottable(ItemId::Sunflower, ItemId::SeedSunflower);
    ltb[TileId::TreeSunflower] = make_tree_loottable(ItemId::Sunflower, ItemId::SeedSunflower);
    ltb[TileId::Water] = make_tile_loottable(ItemId::Water, ItemId::SeedWater);
    ltb[TileId::TreeWater] = make_tree_loottable(ItemId::Water, ItemId::SeedWater);

    ltb.check();

    return ltb;
}