#pragma once

#include <array>
#include <random>
#include <algorithm>
#include <unordered_map>

#include <raylib.h>

#include "Constants.hpp"
#include "Global.hpp"
#include "Items.hpp"
#include "Tiles.hpp"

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

struct DroppedItem{
    ItemId item_id{};
    Vector2 position{};
};

// To access a tile at (x, y) do tiles[y][x] cuz that's more intuitive for me
using TileMap = std::array<std::array<TileId, WORLD_WIDTH>, WORLD_HEIGHT>;

struct DroppedStack{
    ItemStack stack;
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
};

World make_new_world();
bool world_contains_position(Vector2 pos);
void world_respawn(const World& world, Player& player);
void world_colisions_x(World& world);
void world_colisions_y(World& world);
bool world_can_item_be_placed_at(World& world, Vector2 pos, ItemId item_id);
// Places an item if it can be
void world_place_item(World& world, Vector2 pos, ItemStack& stack);
// Drops as much of an item as it can into a specified position in the world, returns if it dropped everything
bool world_drop_item(World& world, Vector2 pos, ItemStack& stack);
bool world_drop_some_item(World& world, Vector2 pos, ItemStack& stack, int32_t count);
bool world_player_drop_item(World& world, ItemStack& stack);
bool world_player_drop_some_item(World& world, ItemStack& stack, int32_t count);
void world_break_tile(World& world, Vector2 pos);