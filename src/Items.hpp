#pragma once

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
};

static constexpr size_t ITEM_COUNT = static_cast<size_t>(ItemId::SeedTileCheckpoint) + 1;

using Items = EnumArray<ItemId, Item, ITEM_COUNT>;

Item inline make_seed(TileId tree, ItemId item){
    return Item{.type = ItemType::Seed, .seed_of = tree, .tree_drop = item};
}

Items inline make_items(){
    Items items;

    items[ItemId::Air] = {};
    items[ItemId::TileDirt] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Dirt,
    };
    items[ItemId::SeedTileDirt] = make_seed(TileId::TreeDirt, ItemId::TileDirt);
    items[ItemId::TilePlatform] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Platform,
    };
    items[ItemId::SeedTilePlatform] = make_seed(TileId::TreePlatform, ItemId::TilePlatform);
    items[ItemId::TileSpike] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Spike,
    };
    items[ItemId::SeedTileSpike] = make_seed(TileId::TreeSpike, ItemId::TileSpike);
    items[ItemId::TileCheckpoint] = Item{
        .type = ItemType::Tile,
        .tile = TileId::Checkpoint,
    };
    items[ItemId::SeedTileCheckpoint] = make_seed(TileId::TreeCheckpoint, ItemId::TileCheckpoint);

    return items;
}