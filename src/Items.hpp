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

static constexpr size_t ITEM_COUNT = static_cast<size_t>(ItemId::SeedTileCheckpoint) + 1;

using Items = EnumArray<ItemId, Item, ITEM_COUNT>;

Items make_items();