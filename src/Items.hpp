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

Item constexpr make_seed(TileId tree, ItemId item){
    return Item{.type = ItemType::Seed, .seed_of = tree, .tree_drop = item};
}

Items constexpr make_items(){
    Items items;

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

    return items;
}