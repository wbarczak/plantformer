#pragma once

#include <array>

#include <raylib.h>

#include "Constants.hpp"
#include "TileId.hpp"
#include "Inventory.hpp"
#include "Timer.hpp"
#include "StackVec.hpp"

struct Player{
    Vector2 pos{50, 30};
    Vector2 vel{};
    int32_t spawn_x{}, spawn_y{};
    Timer ground_buffer = Timer::make(.2f);
    Timer jump_buffer = Timer::make(.2f);
    bool jumped{};
    bool facing_left{};
    bool respawning{};
};

// To access a tile at (x, y) do tiles[y][x] cuz that's more intuitive for me
using TileMap = std::array<std::array<TileId, WORLD_WIDTH>, WORLD_HEIGHT>;

struct DroppedStack : public ItemStack{
    Vector2 pos_within{};
};

using DroppedOnTile = StackVec<DroppedStack, MAX_DROPPED_STACKS_PER_TILE>;

using DroppedMap = std::array<std::array<DroppedOnTile, WORLD_WIDTH>, WORLD_HEIGHT>;

struct TreeInfo{
    Timer timer{};
    bool was_spliced{};
};

using TreeMap = std::array<std::array<TreeInfo, WORLD_WIDTH>, WORLD_HEIGHT>;

struct World{
    TileMap map;
    DroppedMap dropped;
    TreeMap trees;
    
    Player player;

    World static make();
    bool contains(this const World& world, int32_t x, int32_t y);
    bool can_place_at(this const World& world, int32_t x, int32_t y, ItemId item_id);
    void place_at(this World& world, int32_t x, int32_t y, ItemStack& stack);
    void break_at(this World& world, int32_t x, int32_t y);
    void drop_some_at(this World& world, int32_t x, int32_t y, ItemStack& stack, Vector2 pos_within, int32_t count);
    void drop_at(this World& world, int32_t x, int32_t y, ItemStack& stack, Vector2 pos_within);
    void respawn(this World& world);
    void collisions(this World& world);
    int32_t space_at(this World& world, int32_t x, int32_t y, ItemId item_id);
};