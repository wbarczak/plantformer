#include "World.hpp"

#include <random>
#include <iostream>

#include "Constants.hpp"
#include "Inventory.hpp"
#include "Items.hpp"
#include "TileId.hpp"
#include "Tiles.hpp"
#include "math_helpers.hpp"
#include "Global.hpp"

World World::make(){
    World world;
    
    static constexpr size_t MIN_DIRT_DEPTH = WORLD_HEIGHT - WORLD_HEIGHT / 3;
    static constexpr size_t MAX_DIRT_DEPTH = WORLD_HEIGHT - WORLD_HEIGHT / 5;
    static constexpr size_t MIN_STONE_DEPTH = WORLD_HEIGHT - WORLD_HEIGHT / 6;
    static constexpr size_t MAX_STONE_DEPTH = WORLD_HEIGHT - WORLD_HEIGHT / 8;

    std::uniform_int_distribution<> dirt_length_dist{2, 3};
    std::uniform_int_distribution<> dirt_start_depth{MIN_DIRT_DEPTH, MAX_DIRT_DEPTH};
    std::uniform_int_distribution<> y_dist{-1, 1};
    std::uniform_int_distribution<> top_dist{0, 9};
    std::uniform_int_distribution<> tree_height{3, 5};
    size_t last_tree{};
    size_t length{};
    size_t top_y = dirt_start_depth(global.rng);
    for(size_t x{}; x < WORLD_WIDTH; x++){
        if(!length){
            length = dirt_length_dist(global.rng);
            top_y += y_dist(global.rng);
            top_y = std::clamp(top_y, MIN_DIRT_DEPTH, MAX_DIRT_DEPTH);
        }

        length -= 1;
        
        const int32_t top = top_dist(global.rng);

        auto& top_tile_it = world.map[top_y - 1][x];
        if(top < 4){
            top_tile_it = TileId::Grass;
        }
        else if (top < 5 && last_tree + 5 < x){
            last_tree = x;

            const int32_t height = tree_height(global.rng);
            int32_t y = top_y;
            for(; y >= top_y - height; y--){
                world.map[y][x] = TileId::Log;
            }
            
            auto place_leaves = [&](int32_t x, int32_t y){
                if(world.contains(x, y) && world.map[y][x] == TileId::Air){
                    world.map[y][x] = TileId::Foliage;
                }
            };

            place_leaves(x - 2, y);
            place_leaves(x - 1, y + 1);
            place_leaves(x - 1, y);
            place_leaves(x - 1, y - 1);
            place_leaves(x, y);
            place_leaves(x, y - 1);
            place_leaves(x, y - 2);
            place_leaves(x + 1, y + 1);
            place_leaves(x + 1, y);
            place_leaves(x + 1, y - 1);
            place_leaves(x + 2, y);
        }
        else if(top < 6){
            top_tile_it = TileId::Rose;
        }
        else if(top < 7){
            top_tile_it = TileId::Daisy;
        }

        for(size_t y = top_y; y < WORLD_HEIGHT; y++){
            world.map[y][x] = TileId::Dirt;
        }
    }

    std::uniform_int_distribution<> stone_length_dist{1, 2}, stone_start_depth{MIN_STONE_DEPTH, MAX_STONE_DEPTH};
    length = {};
    top_y = stone_start_depth(global.rng);
    for(size_t x{}; x < WORLD_WIDTH; x++){
        if(!length){
            length = stone_length_dist(global.rng);
            top_y += y_dist(global.rng);
            top_y = std::clamp(top_y, MIN_STONE_DEPTH, MAX_STONE_DEPTH);
        }

        length -= 1;
        for(size_t y = top_y; y < WORLD_HEIGHT; y++){
            world.map[y][x] = TileId::Stone;
        }
    }

    return world;
}

bool World::contains(this const World& world, int32_t x, int32_t y){
    return x >= 0 && y >= 0 && x < WORLD_WIDTH && y < WORLD_HEIGHT;
}

bool World::can_place_at(this const World& world, int32_t x, int32_t y, ItemId item_id){
    assert(world.contains(x, y));

    TileId tile_id = world.map[y][x];
    if(tile_id != TileId::Air && global.tiles[tile_id].type != TileType::Tree){
        return false;
    }

    Item item = global.items[item_id];
    switch(item.type){
        case ItemType::Dummy:
            return false;
        case ItemType::Tile:{
            bool colides_with_player = CheckCollisionRecs(
                move_rect_by_vector(PLAYER_HITBOX, world.player.pos),
                {static_cast<float>(x), static_cast<float>(y), 1, 1}
            );

            Tile tile = global.tiles[item.tile];

            return !colides_with_player || tile.colision != TileColision::Solid;
        }
        case ItemType::Seed:{
            const int32_t ground_y = y + 1;
            if(ground_y < WORLD_HEIGHT){
                Tile ground = global.tiles[world.map[ground_y][x]];
                
                switch(ground.colision){
                    case TileColision::Air:
                        return false;
                    case TileColision::Solid:
                    case TileColision::Platform:
                        return true;
                }
            }
            return true;
        }
    }
}

void World::place_at(this World& world, int32_t x, int32_t y, ItemStack& stack){
    assert(world.can_place_at(x, y, stack.item_id));

    Item item = global.items[stack.item_id];

    assert(stack.valid());

    auto& selected_tile = world.map[y][x];
    const TileId current_tile_id = selected_tile;
    const Tile current_tile = global.tiles[current_tile_id];
    TileId tile_id{};

    switch(item.type){
        case ItemType::Dummy:
            return;
        case ItemType::Tile:
            tile_id = item.tile;
            break;
        case ItemType::Seed:{
            tile_id = item.tile;

            auto& tree = world.trees[y][x];
            if(current_tile.type == TileType::Tree){
                if(tree.timer.progress() >= GROW_0 || tree.was_spliced){
                    return;
                }

                for(auto& [i1, i2, r] : global.combinations){
                    if((current_tile_id == i1 && item.tile == i2) || (current_tile_id == i2 && item.tile == i1)){
                        tile_id = r;
                        tree.was_spliced = true;
                        break;
                    }
                }

                if(!tree.was_spliced){
                    return;
                }
            }
            else{
                tree = {};
            }

            tree.timer.begin(global.tiles[item.tile].growth_time);
            break;
        }
    };

    stack.remove(1);
    selected_tile = tile_id;
}

void World::break_at(this World& world, int32_t x, int32_t y){
    assert(world.contains(x, y));

    TileId tile_id = world.map[y][x];
    if(tile_id == TileId::Air){
        return;
    }

    world.map[y][x] = {};

    Tile tile = global.tiles[tile_id];
    switch(tile.type){
        case TileType::None:
        case TileType::Checkpoint:
        case TileType::Hazard:
        case TileType::Liquid:
            break;
        case TileType::Tree:
            if(!world.trees[y][x].timer.done()){
                return;
            }
            break;
    }

    auto dropped = global.loot[tile_id].roll();
    for(auto& stack : dropped){
        std::uniform_real_distribution<> dist(.25f, .75f);
        world.drop_at(x, y, stack, {static_cast<float>(dist(global.rng)), static_cast<float>(dist(global.rng))});
    }
}

void World::drop_some_at(this World& world, int32_t x, int32_t y, ItemStack& stack, Vector2 pos_within, int32_t count){
    assert(stack.count >= count && world.space_at(x, y, stack.item_id) >= count);

    auto& stacks = world.dropped[y][x];
    for(auto& dropped : stacks){
        if(dropped.item_id == stack.item_id){
            const int32_t to_drop = std::min(dropped.free(), count);
            dropped.merge_some(stack, to_drop);
            count -= to_drop;

            if(!count){
                return;
            }
        }
    }

    if(stacks.free_capacity()){
        stacks.add({});
        stacks.back().merge_some(stack, count);
        stacks.back().pos_within = pos_within;
    }
}

void World::drop_at(this World& world, int32_t x, int32_t y, ItemStack& stack, Vector2 pos_within){
    const int32_t count = std::min(world.space_at(x, y, stack.item_id), stack.count);
    world.drop_some_at(x, y, stack, pos_within, count);
}

void World::respawn(this World& world){
    auto& player = world.player;
    
    if(global.tiles[world.map[player.spawn_y][player.spawn_x]].type == TileType::Checkpoint){
        player.pos.x = player.spawn_x + .5;
        player.pos.y = player.spawn_y + 1 - SKIN_WIDTH;
    }
    else{
        player.pos = {};
    }

    player.respawning = true;
    player.vel = {};
}

void World::collisions(this World& world){
    auto& player = world.player;
    
    Rectangle starting_hurtbox = move_rect_by_vector(PLAYER_HITBOX, player.pos);
    Rectangle hurtbox = starting_hurtbox;
    hurtbox.x += player.vel.x * DT;

    auto coords = RectCoords::make(hurtbox);

    if(coords.min_x < 0){
        hurtbox.x = 0 + SKIN_WIDTH;
        player.vel.x = 0;
    }
    if (coords.max_x > WORLD_WIDTH){
        hurtbox.x = WORLD_WIDTH - hurtbox.width - SKIN_WIDTH;
        player.vel.x = 0;
    }
    
    coords.calcualte(hurtbox);

    for (int32_t y = coords.min_y; y <= coords.max_y; y++){
        TileId tile_id = world.map[y][coords.min_x];
        auto& tile = global.tiles[tile_id];

        switch(tile.colision){
            case TileColision::Solid:{
                hurtbox.x = ceilf(coords.min_x) + SKIN_WIDTH;
                player.vel.x = 0;

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
                    case TileType::Liquid:
                        break;
                    case TileType::Hazard:
                        world.respawn();
                        break;
                }

                break;
            }
            case TileColision::Air:
            case TileColision::Platform:
                break;
        }
    }

    for (int32_t y = coords.min_y; y <= coords.max_y; y++){
        TileId tile_id = world.map[y][coords.max_x];
        auto& tile = global.tiles[tile_id];

        switch(tile.colision){
            case TileColision::Solid:{
                hurtbox.x = floorf(coords.max_x) - hurtbox.width - SKIN_WIDTH;
                player.vel.x = 0;

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
                    case TileType::Liquid:
                        break;
                    case TileType::Hazard:
                        world.respawn();
                        break;
                }

                break;
            }
            case TileColision::Air:
            case TileColision::Platform:
                break;
        }
    }

    hurtbox.y += player.vel.y * DT;
    coords.calcualte(hurtbox);

    if(coords.min_y < 0){
        hurtbox.y = 0 + SKIN_WIDTH;
        //player.vel.y = 0;
    }
    if (coords.max_y > WORLD_HEIGHT){
        hurtbox.y = WORLD_HEIGHT - hurtbox.height - SKIN_WIDTH;
        player.vel.y = 0;
        player.ground_buffer.restart();
    }

    coords.calcualte(hurtbox);

    for (int32_t x = coords.min_x; x <= coords.max_x; x++){
        TileId tile_id = world.map[coords.min_y][x];
        auto& tile = global.tiles[tile_id];

        switch(tile.colision){
            case TileColision::Solid:{
                hurtbox.y = ceilf(coords.min_y) + SKIN_WIDTH;
                //player.vel.y = 0;

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
                    case TileType::Liquid:
                        break;
                    case TileType::Hazard:
                        world.respawn();
                        break;
                }

                break;
            }
            case TileColision::Air:
            case TileColision::Platform:
                break;
        }
    }

    for (int32_t x = coords.min_x; x <= coords.max_x; x++){
        TileId tile_id = world.map[coords.max_y][x];
        auto& tile = global.tiles[tile_id];

        auto ground_colision = [&]{
            hurtbox.y = floorf(coords.max_y) - hurtbox.height - SKIN_WIDTH;
            player.vel.y = 0;
            player.ground_buffer.restart();
        };

        switch(tile.colision){
            case TileColision::Solid:{
                ground_colision();

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
                    case TileType::Liquid:
                        break;
                    case TileType::Hazard:
                        world.respawn();
                        break;
                }

                break;
            }
            case TileColision::Platform:{
                if(global.input.dir.y >= Y_THRESHHOLD_TO_GO_DOWN_A_PLATFORM && global.input.jump_held){
                    break;
                }
                if(floor(hurtbox.y + hurtbox.height) > floor(starting_hurtbox.y + starting_hurtbox.height)){
                    switch(tile.type){
                        case TileType::None:
                        case TileType::Tree:
                        case TileType::Checkpoint:
                        case TileType::Liquid:
                            break;
                        case TileType::Hazard:
                            world.respawn();
                            break;
                    }

                    ground_colision();
                }
                break;
            }
            case TileColision::Air:
                break;
        }
    }

    if(!player.respawning){
        player.pos.x += hurtbox.x - starting_hurtbox.x;
        player.pos.y += hurtbox.y - starting_hurtbox.y;
    }
}

int32_t World::space_at(this World& world, int32_t x, int32_t y, ItemId item_id){
    assert(world.contains(x, y));

    if(world.map[y][x] != TileId::Air){
        return 0;
    }

    int32_t count{};

    auto& stacks = world.dropped[y][x];
    for(auto& stack : stacks){
        if(stack.item_id == item_id){
            count += stack.free();
        }
    }

    count += stacks.free_capacity() * global.items[item_id].stack_size;

    return count;
}