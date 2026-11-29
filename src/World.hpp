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
    
    Inventory inv;
    Player player;
};

TreeInfo inline make_tree_info(float time_to_grow){
    TreeInfo info;
    info.grow_start = global.elapsed;
    info.grow_end = global.elapsed + time_to_grow;
    return info;
}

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

bool inline world_contains_position(Vector2 pos){
    return pos.x >= 0 && pos.y >= 0 && pos.x < WORLD_WIDTH && pos.y < WORLD_HEIGHT;
}

// Places an item if it can be
void inline world_place_item(World& world, Vector2 pos, ItemStack& stack){
    assert(world_contains_position(pos));

    if(world.map[pos.y][pos.x] != TileId::Air){
        return;
    }

    ItemType type = global.items[stack.item_id].type;

    assert(stack_valid(stack));

    TileId tile_id{};

    switch(type){
        case ItemType::Tile:
            tile_id = global.items[stack.item_id].tile;
            if(stack_remove_exact(stack)){
                world.map[pos.y][pos.x] = tile_id;
            }
            break;
        case ItemType::Seed:{
            tile_id = global.items[stack.item_id].seed_of;
            const int32_t ground_y = pos.y + 1;


            if(ground_y < WORLD_HEIGHT){
                Tile ground = global.tiles[world.map[ground_y][pos.x]];
                
                switch(ground.colision){
                    case TileColision::Air:
                        return;
                    case TileColision::Solid:
                    case TileColision::Platform:
                    case TileColision::Hazard:
                        break;
                }
            }

            if(stack_remove_exact(stack)){
                world.map[pos.y][pos.x] = tile_id;
                world.trees[pos.y][pos.x] = make_tree_info(5);
            }
            break;
        }
        case ItemType::Dummy:
            return;
    };
}

// Drops as much of an item as it can into a specified position in the world, returns if it dropped everything
bool inline world_drop_item(World& world, Vector2 pos, ItemStack& stack){
    if(!world_contains_position(pos)){
        return false;
    }
    auto& dropped = world.dropped[pos.y][pos.x];

    for(auto& [dropped_stack, _] : dropped){

        if(dropped_stack.item_id == stack.item_id && stack_merge(dropped_stack, stack)){
            return true;
        }
    }

    std::uniform_real_distribution<> dist(.25f, .75f);

    for(auto& [dropped_stack, pos] : dropped){
        if(dropped_stack.item_id == ItemId::Air){
            std::swap(dropped_stack, stack);
            pos.x = dist(global.rng);
            pos.y = dist(global.rng);
            return true;
        }
    }

    return false;
}

bool inline world_drop_some_item(World& world, Vector2 pos, ItemStack& stack, int32_t count){
    ItemStack to_drop{};
    stack_move_some(to_drop, stack, count);
    if(!world_drop_item(world, pos, to_drop)){
        stack_merge(stack, to_drop);
        return false;
    }
    return true;
}

void inline world_break_tile(World& world, Vector2 pos){
    assert(world_contains_position(pos));

    TileId tile_id = world.map[pos.y][pos.x];
    if(tile_id == TileId::Air){
        return;
    }

    world.map[pos.y][pos.x] = {};

    auto grow_end = world.trees[pos.y][pos.x].grow_end;
    if(global.tiles[tile_id].behaviour == TileBehaviour::Tree && global.elapsed < grow_end){
        return;
    }

    auto dropped = roll_loot_table(global.loot[tile_id]);
    for(auto& stack : dropped){
        world_drop_item(world, pos, stack);
    }
}