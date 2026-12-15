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
    int32_t stack_size = NORMAL_STACK_SIZE;
};

using Items = EnumArray<ItemId, Item, ITEM_COUNT>;

Items constexpr make_items(){
    Items items;

    auto make_seed = [](TileId tree){
        return Item{.type = ItemType::Seed, .tile = tree};
    };

    items[ItemId::Air] = {};
    items[ItemId::Dirt] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Dirt,
    };
    items[ItemId::SeedDirt] = make_seed(TileId::TreeDirt);
    items[ItemId::WoodenPlatform] = Item{
        .type = ItemType::Tile,
        .tile = TileId::WoodenPlatform,
    };
    items[ItemId::SeedWoodenPlatform] = make_seed(TileId::TreeWoodenPlatform);
    items[ItemId::IronSpike] = Item{
        .type = ItemType::Tile,
        .tile = TileId::IronSpike,
    };
    items[ItemId::SeedIronSpike] = make_seed(TileId::TreeIronSpike);
    items[ItemId::FlowerCheckpoint] = Item{
        .type = ItemType::Tile,
        .tile = TileId::FlowerCheckpoint,
    };
    items[ItemId::SeedFlowerCheckpoint] = make_seed(TileId::TreeFlowerCheckpoint);
    items[ItemId::BlackBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::BlackBlock,
    };
    items[ItemId::SeedBlackBlock] = make_seed(TileId::TreeBlackBlock);
    items[ItemId::DarkBlueBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::DarkBlueBlock,
    };
    items[ItemId::SeedDarkBlueBlock] = make_seed(TileId::TreeDarkBlueBlock);
    items[ItemId::DarkGreenBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::DarkGreenBlock,
    };
    items[ItemId::SeedDarkGreenBlock] = make_seed(TileId::TreeDarkGreenBlock);
    items[ItemId::TurquoiseBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::TurquoiseBlock,
    };
    items[ItemId::SeedTurquoiseBlock] = make_seed(TileId::TreeTurquoiseBlock);
    items[ItemId::DarkRedBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::DarkRedBlock,
    };
    items[ItemId::SeedDarkRedBlock] = make_seed(TileId::TreeDarkRedBlock);
    items[ItemId::PurpleBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::PurpleBlock,
    };
    items[ItemId::SeedPurpleBlock] = make_seed(TileId::TreePurpleBlock);
    items[ItemId::OrangeBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::OrangeBlock,
    };
    items[ItemId::SeedOrangeBlock] = make_seed(TileId::TreeOrangeBlock);
    items[ItemId::GrayBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::GrayBlock,
    };
    items[ItemId::SeedGrayBlock] = make_seed(TileId::TreeGrayBlock);
    items[ItemId::LilacBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::LilacBlock,
    };
    items[ItemId::SeedLilacBlock] = make_seed(TileId::TreeLilacBlock);
    items[ItemId::BlueBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::BlueBlock,
    };
    items[ItemId::SeedBlueBlock] = make_seed(TileId::TreeBlueBlock);
    items[ItemId::GreenBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::GreenBlock,
    };
    items[ItemId::SeedGreenBlock] = make_seed(TileId::TreeGreenBlock);
    items[ItemId::CyanBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::CyanBlock,
    };
    items[ItemId::SeedCyanBlock] = make_seed(TileId::TreeCyanBlock);
    items[ItemId::RedBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::RedBlock,
    };
    items[ItemId::SeedRedBlock] = make_seed(TileId::TreeRedBlock);
    items[ItemId::PinkBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::PinkBlock,
    };
    items[ItemId::SeedPinkBlock] = make_seed(TileId::TreePinkBlock);
    items[ItemId::YellowBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::YellowBlock,
    };
    items[ItemId::SeedYellowBlock] = make_seed(TileId::TreeYellowBlock);
    items[ItemId::WhiteBlock] = Item{
        .type = ItemType::Tile,
        .tile = TileId::WhiteBlock,
    };
    items[ItemId::SeedWhiteBlock] = make_seed(TileId::TreeWhiteBlock);
    items[ItemId::Foliage] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Foliage,
    };
    items[ItemId::SeedFoliage] = make_seed(TileId::TreeFoliage);
    items[ItemId::Log] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Log,
    };
    items[ItemId::SeedLog] = make_seed(TileId::TreeLog);
    items[ItemId::Grass] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Grass,
    };
    items[ItemId::SeedGrass] = make_seed(TileId::TreeGrass);
    items[ItemId::Stone] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Stone,
    };
    items[ItemId::SeedStone] = make_seed(TileId::TreeStone);
    items[ItemId::Rose] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Rose,
    };
    items[ItemId::SeedRose] = make_seed(TileId::TreeRose);
    items[ItemId::Daisy] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Daisy,
    };
    items[ItemId::SeedDaisy] = make_seed(TileId::TreeDaisy);
    items[ItemId::Wood] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Wood,
    };
    items[ItemId::SeedWood] = make_seed(TileId::TreeWood);
    items[ItemId::Brick] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Brick,
    };
    items[ItemId::SeedBrick] = make_seed(TileId::TreeBrick);
    items[ItemId::Sunflower] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Sunflower,
    };
    items[ItemId::SeedSunflower] = make_seed(TileId::TreeSunflower);
    items[ItemId::Water] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Water,
    };
    items[ItemId::SeedWater] = make_seed(TileId::TreeWater);

    items.check();

    return items;
}