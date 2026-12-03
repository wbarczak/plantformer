#pragma once

#include <array>

#include <raylib.h>

#include "Constants.hpp"
#include "Tiles.hpp"
#include "Inventory.hpp"

struct Position{
    int32_t x{}, y{};
};

struct Player{
    Vector2 pos{50, 40};
    Vector2 vel{};
    Position spawnpoint;
    bool grounded = false;
    bool facing_left = false;
    bool respawning = false;
};

// To access a tile at (x, y) do tiles[y][x] cuz that's more intuitive for me
using TileMap = std::array<std::array<TileId, WORLD_WIDTH>, WORLD_HEIGHT>;

struct DroppedStack : public ItemStack{
    Vector2 pos_within{};
};

using DroppedOnTile = std::array<DroppedStack, MAX_DROPPED_STACKS_PER_TILE>;

using DroppedMap = std::array<std::array<DroppedOnTile, WORLD_WIDTH>, WORLD_HEIGHT>;

struct TreeInfo{
    float grow_start{};
    float grow_end{};
};

using TreeMap = std::array<std::array<TreeInfo, WORLD_WIDTH>, WORLD_HEIGHT>;

struct World{
    TileMap map;
    DroppedMap dropped;
    TreeMap trees;
    
    Player player;

    World static make();
    bool contains(this World& world, int32_t x, int32_t y);
    bool can_place_at(this World& world, int32_t x, int32_t y, ItemId item_id);
    void place_at(this World& world, int32_t x, int32_t y, ItemStack& stack);
    void break_at(this World& world, int32_t x, int32_t y);
    void respawn(this World& world);
    void collisions(this World& world);
    int32_t space(this World& world, int32_t x, int32_t y, ItemId item_id);
};

// Drops as much of an item as it can into a specified position in the world, returns if it dropped everything
bool world_drop_item(World& world, Vector2 pos, ItemStack& stack);
bool world_drop_some_item(World& world, Vector2 pos, ItemStack& stack, int32_t count);
bool world_player_drop_item(World& world, ItemStack& stack);
bool world_player_drop_some_item(World& world, ItemStack& stack, int32_t count);