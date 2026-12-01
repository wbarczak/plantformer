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
    items[ItemId::Platform] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Platform,
    };
    items[ItemId::SeedPlatform] = make_seed(TileId::TreePlatform, ItemId::Platform);
    items[ItemId::Spike] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Spike,
    };
    items[ItemId::SeedSpike] = make_seed(TileId::TreeSpike, ItemId::Spike);
    items[ItemId::Checkpoint] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Checkpoint,
    };
    items[ItemId::SeedCheckpoint] = make_seed(TileId::TreeCheckpoint, ItemId::Checkpoint);

    return items;
}