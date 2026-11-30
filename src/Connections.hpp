#pragma once

#include "Items.hpp"
#include "TileId.hpp"
#include "ItemId.hpp"
#include "EnumArray.hpp"

struct Bundle{
    TileId tile{};
    TileId tree{};
    ItemId item{};
    ItemId seed{};
};

struct Connections{
    EnumArray<TileId, Bundle, TILE_COUNT> tile{};
    EnumArray<TileId, Bundle, TILE_COUNT> tree{};
    EnumArray<ItemId, Bundle, ITEM_COUNT> item{};
    EnumArray<ItemId, Bundle, ITEM_COUNT> seed{};
};

Connections make_connections();