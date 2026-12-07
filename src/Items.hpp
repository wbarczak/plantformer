#pragma once

#include "Constants.hpp"
#include "ItemId.hpp"
#include "EnumArray.hpp"
#include "TileId.hpp"

enum class ItemType : uint8_t{
    Dummy,
    Tile,
    Seed,
};

struct Item{
    ItemType type{};
    TileId tile{};
    TileId seed_of{};
    ItemId tree_drop{};
    int32_t stack_size = NORMAL_STACK_SIZE;
};

using Items = EnumArray<ItemId, Item, ITEM_COUNT>;

Items constexpr make_items(){
    Items items;

    auto make_seed = [](TileId tree, ItemId item){
        return Item{.type = ItemType::Seed, .seed_of = tree, .tree_drop = item};
    };

    items[ItemId::Air] = {};
    items[ItemId::Dirt] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Dirt,
    };
    items[ItemId::SeedDirt] = make_seed(TileId::TreeDirt, ItemId::Dirt);
    items[ItemId::WoodenPlatform] = Item{
        .type = ItemType::Tile,
        .tile = TileId::WoodenPlatform,
    };
    items[ItemId::SeedWoodenPlatform] = make_seed(TileId::TreeWoodenPlatform, ItemId::WoodenPlatform);
    items[ItemId::IronSpike] = Item{
        .type = ItemType::Tile,
        .tile = TileId::IronSpike,
    };
    items[ItemId::SeedIronSpike] = make_seed(TileId::TreeIronSpike, ItemId::IronSpike);
    items[ItemId::FlowerCheckpoint] = Item{
        .type = ItemType::Tile,
        .tile = TileId::FlowerCheckpoint,
    };
    items[ItemId::SeedFlowerCheckpoint] = make_seed(TileId::TreeFlowerCheckpoint, ItemId::FlowerCheckpoint);
    items[ItemId::BlackBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::BlackBlock,
    };
    items[ItemId::SeedBlackBlock] = make_seed(TileId::TreeBlackBlock, ItemId::BlackBlock);
    items[ItemId::DarkBlueBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::DarkBlueBlock,
    };
    items[ItemId::SeedDarkBlueBlock] = make_seed(TileId::TreeDarkBlueBlock, ItemId::DarkBlueBlock);
    items[ItemId::DarkGreenBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::DarkGreenBlock,
    };
    items[ItemId::SeedDarkGreenBlock] = make_seed(TileId::TreeDarkGreenBlock, ItemId::DarkGreenBlock);
    items[ItemId::TurquoiseBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::TurquoiseBlock,
    };
    items[ItemId::SeedTurquoiseBlock] = make_seed(TileId::TreeTurquoiseBlock, ItemId::TurquoiseBlock);
    items[ItemId::DarkRedBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::DarkRedBlock,
    };
    items[ItemId::SeedDarkRedBlock] = make_seed(TileId::TreeDarkRedBlock, ItemId::DarkRedBlock);
    items[ItemId::PurpleBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::PurpleBlock,
    };
    items[ItemId::SeedPurpleBlock] = make_seed(TileId::TreePurpleBlock, ItemId::PurpleBlock);
    items[ItemId::OrangeBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::OrangeBlock,
    };
    items[ItemId::SeedOrangeBlock] = make_seed(TileId::TreeOrangeBlock, ItemId::OrangeBlock);
    items[ItemId::GrayBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::GrayBlock,
    };
    items[ItemId::SeedGrayBlock] = make_seed(TileId::TreeGrayBlock, ItemId::GrayBlock);
    items[ItemId::LilacBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::LilacBlock,
    };
    items[ItemId::SeedLilacBlock] = make_seed(TileId::TreeLilacBlock, ItemId::LilacBlock);
    items[ItemId::BlueBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::BlueBlock,
    };
    items[ItemId::SeedBlueBlock] = make_seed(TileId::TreeBlueBlock, ItemId::BlueBlock);
    items[ItemId::GreenBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::GreenBlock,
    };
    items[ItemId::SeedGreenBlock] = make_seed(TileId::TreeGreenBlock, ItemId::GreenBlock);
    items[ItemId::CyanBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::CyanBlock,
    };
    items[ItemId::SeedCyanBlock] = make_seed(TileId::TreeCyanBlock, ItemId::CyanBlock);
    items[ItemId::RedBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::RedBlock,
    };
    items[ItemId::SeedRedBlock] = make_seed(TileId::TreeRedBlock, ItemId::RedBlock);
    items[ItemId::PinkBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::PinkBlock,
    };
    items[ItemId::SeedPinkBlock] = make_seed(TileId::TreePinkBlock, ItemId::PinkBlock);
    items[ItemId::YellowBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::YellowBlock,
    };
    items[ItemId::SeedYellowBlock] = make_seed(TileId::TreeYellowBlock, ItemId::YellowBlock);
    items[ItemId::WhiteBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::WhiteBlock,
    };
    items[ItemId::SeedWhiteBlock] = make_seed(TileId::TreeWhiteBlock, ItemId::WhiteBlock);

    return items;
}