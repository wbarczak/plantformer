#pragma once

#include <cstdlib>
#include <cstdint>

enum class ItemId : uint16_t{
    Air,
    Dirt,
    SeedDirt,
    Platform,
    SeedPlatform,
    Spike,
    SeedSpike,
    Checkpoint,
    SeedCheckpoint,
};

static constexpr size_t ITEM_COUNT = static_cast<size_t>(ItemId::SeedCheckpoint) + 1;