#pragma once

#include <cstdint>
#include <cstdlib>

enum class TileId : uint16_t{
    Air,
    Dirt,
    TreeDirt,
    WoodenPlatform,
    TreeWoodenPlatform,
    IronSpike,
    TreeIronSpike,
    FlowerCheckpoint,
    TreeFlowerCheckpoint,
};

static constexpr size_t TILE_COUNT = static_cast<size_t>(TileId::TreeFlowerCheckpoint) + 1;