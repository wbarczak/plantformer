#pragma once

#include <array>
#include <random>
#include <algorithm>

#include <raylib.h>

#include "Constants.hpp"
#include "Global.hpp"
#include "Items.hpp"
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

struct DroppedItem{
    ItemId item_id = ItemId::Air;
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

struct World{
    TileMap map;
    DroppedMap dropped;
    
    Inventory inv;
    Player player;
};

World inline make_new_world(){
    World world;
    world.inv = make_new_inventory();
    
    static constexpr size_t HALF_WORLD_HEIGHT = WORLD_HEIGHT - WORLD_HEIGHT / 4;
    for(size_t i{}; i < HALF_WORLD_HEIGHT; i++){
        world.map[i].fill(TileId::Air);
    }
    for(size_t i = HALF_WORLD_HEIGHT; i < WORLD_HEIGHT; i++){
        world.map[i].fill(TileId::Dirt);
    }

    return world;
}

bool inline is_pos_within_world(Vector2 pos){
    return pos.x >= 0 && pos.y >= 0 && pos.x < WORLD_WIDTH && pos.y < WORLD_HEIGHT;
}

// Places an item if it can be
void inline world_place_item(World& world, Vector2 pos, ItemStack& stack){
    assert(is_pos_within_world(pos));

    if(world.map[pos.y][pos.x] != TileId::Air){
        return;
    }

    ItemType type = global.items[stack.item_id].type;

    switch(type){
        case ItemType::Tile:
            break;
        case ItemType::Dummy:
            return;
    };

    assert(stack.count);

    TileId tile_id = global.items[stack.item_id].tile;

    if(stack_remove_exact(stack)){
        world.map[pos.y][pos.x] = tile_id;
    }
}

// Drops as much of an item as it can into a specified position in the world
void inline world_drop_item(World& world, Vector2 pos, ItemStack& stack){
    assert(is_pos_within_world(pos));
    auto& dropped = world.dropped[pos.y][pos.x];

    for(auto& [dropped_stack, _] : dropped){

        if(dropped_stack.item_id == stack.item_id && stack_merge(dropped_stack, stack)){
            return;
        }
    }

    std::uniform_real_distribution<> dist(.25f, .75f);

    for(auto& [dropped_stack, pos] : dropped){
        if(dropped_stack.item_id == ItemId::Air){
            std::swap(dropped_stack, stack);
            pos.x = dist(global.rng);
            pos.y = dist(global.rng);
            return;
        }
    }
}

void inline world_break_tile(World& world, Vector2 pos){
    assert(is_pos_within_world(pos));

    TileId tile_id = world.map[pos.y][pos.x];
    if(tile_id == TileId::Air){
        return;
    }
    world.map[pos.y][pos.x] = {};

    ItemStack dropped{global.loottables[tile_id], 1};
    world_drop_item(world, pos, dropped);
}