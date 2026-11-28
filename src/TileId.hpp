#pragma once

#include <cstdint>
#include <cstdlib>

enum class TileId : uint16_t{
    Air,
    Dirt,
    TreeDirt,
    Platform,
    TreePlatform,
    Spike,
    TreeSpike,
    Checkpoint,
    TreeCheckpoint,
};

static constexpr size_t TILE_COUNT = static_cast<size_t>(TileId::TreeCheckpoint) + 1;