#include "World.hpp"

#include "Constants.hpp"
#include "math_helpers.hpp"
#include "Global.hpp"

TreeInfo static make_tree_info(float time_to_grow){
    TreeInfo info;
    info.grow_start = global.elapsed;
    info.grow_end = global.elapsed + time_to_grow;
    return info;
}

World World::make(){
    World world;
    
    static constexpr size_t HALF_WORLD_HEIGHT = WORLD_HEIGHT - WORLD_HEIGHT / 4;
    for(size_t i{}; i < HALF_WORLD_HEIGHT; i++){
        world.map[i].fill(TileId::Air);
    }
    for(size_t i = HALF_WORLD_HEIGHT; i < WORLD_HEIGHT; i++){
        world.map[i].fill(TileId::Dirt);
    }

    return world;
}

bool World::contains(this World& world, int32_t x, int32_t y){
    return x >= 0 && y >= 0 && x < WORLD_WIDTH && y < WORLD_HEIGHT;
}

bool World::can_place_at(this World& world, int32_t x, int32_t y, ItemId item_id){
    assert(world.contains(x, y));

    if(world.map[y][x] != TileId::Air){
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

    ItemType type = global.items[stack.item_id].type;

    assert(stack.valid());

    TileId tile_id{};

    switch(type){
        case ItemType::Dummy:
            return;
        case ItemType::Tile:
            tile_id = global.items[stack.item_id].tile;
            stack.remove(1);
            world.map[y][x] = tile_id;
            break;
        case ItemType::Seed:{
            tile_id = global.items[stack.item_id].seed_of;
            stack.remove(1);
            world.map[y][x] = tile_id;
            world.trees[y][x] = make_tree_info(5);
            break;
        }
    };
}

void World::respawn(this World& world){
    auto& player = world.player;
    
    if(world.map[player.spawnpoint.y][player.spawnpoint.x] == TileId::Checkpoint){
        player.pos.x = player.spawnpoint.x + .5;
        player.pos.y = player.spawnpoint.y + 1 - SKIN_WIDTH;
    }
    else{
        player.pos = {};
    }

    player.respawning = true;
    player.vel = {};
}

void World::collisions(this World& world){
    auto& player = world.player;

    player.grounded = false;
    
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
        player.grounded = true;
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
            player.grounded = true;
        };

        switch(tile.colision){
            case TileColision::Solid:{
                ground_colision();

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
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

int32_t World::space(this World& world, int32_t x, int32_t y, ItemId item_id){
    assert(world.contains(x, y));

    int32_t count{};
    for(auto& stack : world.dropped[y][x]){
        if(stack.item_id == item_id){
            count += stack.free();
        }
        else if(stack.empty()){
            count += global.items[item_id].stack_size;
        }
    }

    return count;
}

// Drops as much of an item as it can into a specified position in the world, returns if it dropped everything
bool world_drop_item(World& world, Vector2 pos, ItemStack& stack){
    if(!world.contains(pos.x, pos.y)){
        return false;
    }
    auto& dropped = world.dropped[pos.y][pos.x];

    for(auto& dropped_stack : dropped){
        if(!dropped_stack.empty() && dropped_stack.item_id == stack.item_id){
            dropped_stack.merge(stack);

            if(stack.empty()){
                return true;
            }
        }
    }

    std::uniform_real_distribution<> dist(.25f, .75f);

    for(auto& dropped_stack : dropped){
        if(dropped_stack.empty()){
            dropped_stack.merge(stack);
            dropped_stack.pos_within.x = dist(global.rng);
            dropped_stack.pos_within.y = dist(global.rng);
            return true;
        }
    }

    return false;
}

bool world_drop_some_item(World& world, Vector2 pos, ItemStack& stack, int32_t count){
    ItemStack to_drop{};
    to_drop.merge_some(stack, count);
    if(!world_drop_item(world, pos, to_drop)){
        stack.merge(to_drop);
        return false;
    }
    return true;
}

bool world_player_drop_item(World& world, ItemStack& stack){
    Vector2 pos = world.player.pos;
    pos.y += PLAYER_HITBOX.y + PLAYER_HITBOX.height / 2;
    pos.x += world.player.facing_left? -1 : 1;

    if(!world.contains(pos.x, pos.y)){
        return false;
    }
    auto& dropped = world.dropped[pos.y][pos.x];

    for(auto& dropped_stack : dropped){
        if(!dropped_stack.empty() && dropped_stack.item_id == stack.item_id){
            dropped_stack.merge(stack);

            if(stack.empty()){
                return true;
            }
        }
    }

    std::uniform_real_distribution<> dist(.25f, .75f);

    for(auto& dropped_stack : dropped){
        if(dropped_stack.item_id == ItemId::Air){
            dropped_stack.merge(stack);
            dropped_stack.pos_within.x = pos.x - floorf(pos.x);
            dropped_stack.pos_within.y = dist(global.rng);
            return true;
        }
    }

    return false;
}

bool world_player_drop_some_item(World& world, ItemStack& stack, int32_t count){
    ItemStack to_drop{};
    to_drop.merge_some(stack, count);
    if(!world_player_drop_item(world, to_drop)){
        stack.merge(to_drop);
        return false;
    }
    return true;
}

void world_break_tile(World& world, Vector2 pos){
    assert(world.contains(pos.x, pos.y));

    TileId tile_id = world.map[pos.y][pos.x];
    if(tile_id == TileId::Air){
        return;
    }

    world.map[pos.y][pos.x] = {};

    auto grow_end = world.trees[pos.y][pos.x].grow_end;
    if(global.tiles[tile_id].type == TileType::Tree && global.elapsed < grow_end){
        return;
    }

    auto dropped = global.loot[tile_id].roll();
    for(auto& stack : dropped){
        world_drop_item(world, pos, stack);
    }
}