#pragma once

#include <cstdlib>
#include <cstdint>

enum class ItemId : uint16_t{
    Air,
    Dirt,
    SeedDirt,
    WoodenPlatform,
    SeedWoodenPlatform,
    IronSpike,
    SeedIronSpike,
    FlowerCheckpoint,
    SeedFlowerCheckpoint,
};

static constexpr size_t ITEM_COUNT = static_cast<size_t>(ItemId::SeedFlowerCheckpoint) + 1;