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

World make_new_world(){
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

bool world_contains_position(Vector2 pos){
    return pos.x >= 0 && pos.y >= 0 && pos.x < WORLD_WIDTH && pos.y < WORLD_HEIGHT;
}

void world_respawn(const World& world, Player& player){
    player.respawning = true;
    if(world.map[player.spawnpoint.y][player.spawnpoint.x] == TileId::Checkpoint){
        player.pos.x = player.spawnpoint.x + .5;
        player.pos.y = player.spawnpoint.y + 1 - SKIN_WIDTH;
    }
    else{
        player.pos = {};
    }
    player.vel = {};
}

void world_colisions_x(World& world){
    const auto& tiles = global.tiles;
    auto& player = world.player;
    
    Rectangle starting_hurtbox = PLAYER_HITBOX;
    starting_hurtbox.x += player.pos.x;
    starting_hurtbox.y += player.pos.y;
    Rectangle hurtbox = starting_hurtbox;
    hurtbox.x += player.vel.x * DT;

    if(hurtbox.x < 0){
        hurtbox.x = 0 + SKIN_WIDTH;
        player.vel.x = 0;
    }
    if (hurtbox.x + hurtbox.width > WORLD_WIDTH){
        hurtbox.x = WORLD_WIDTH - hurtbox.width - SKIN_WIDTH;
        player.vel.x = 0;
    }
    
    int32_t start_y = hurtbox.y;
    int32_t end_y = hurtbox.y + hurtbox.height;
    int32_t start_x = hurtbox.x;
    int32_t end_x = hurtbox.x + hurtbox.width;

    for (int32_t y = start_y; y <= end_y; y++){
        TileId tile_id = world.map[y][start_x];
        auto& tile = tiles[tile_id];

        switch(tile.colision){
            case TileColision::Solid:{
                hurtbox.x = start_x + 1 + SKIN_WIDTH;
                player.vel.x = 0;

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
                        break;
                    case TileType::Hazard:
                        world_respawn(world, player);
                        break;
                }

                break;
            }
            case TileColision::Air:
            case TileColision::Platform:
                break;
        }
    }

    start_x = hurtbox.x;
    end_x = hurtbox.x + hurtbox.width;

    for (int32_t y = start_y; y <= end_y; y++){
        TileId tile_id = world.map[y][end_x];
        auto& tile = tiles[tile_id];

        switch(tile.colision){
            case TileColision::Solid:{
                hurtbox.x = end_x - hurtbox.width - SKIN_WIDTH;
                player.vel.x = 0;

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
                        break;
                    case TileType::Hazard:
                        world_respawn(world, player);
                        break;
                }

                break;
            }
            case TileColision::Air:
            case TileColision::Platform:
                break;
        }
    }

    if(!player.respawning){
        player.pos.x += hurtbox.x - starting_hurtbox.x;
    }
}

void world_colisions_y(World& world){
    const auto& tiles = global.tiles;
    auto& player = world.player;
    
    Rectangle starting_hurtbox = PLAYER_HITBOX;
    starting_hurtbox.x += player.pos.x;
    starting_hurtbox.y += player.pos.y;
    Rectangle hurtbox = starting_hurtbox;
    hurtbox.y += player.vel.y * DT;

    player.grounded = false;

    if(hurtbox.y < 0){
        hurtbox.y = 0 + SKIN_WIDTH;
        //player.vel.y = 0;
    }
    if (hurtbox.y + hurtbox.height > WORLD_HEIGHT){
        hurtbox.y = WORLD_HEIGHT - hurtbox.height - SKIN_WIDTH;
        player.vel.y = 0;
        player.grounded = true;
    }

    int32_t start_x = hurtbox.x;
    int32_t end_x = hurtbox.x + hurtbox.width;
    int32_t start_y = hurtbox.y;
    int32_t end_y = hurtbox.y + hurtbox.height;

    for (int32_t x = start_x; x <= end_x; x++){
        TileId tile_id = world.map[start_y][x];
        auto& tile = tiles[tile_id];

        switch(tile.colision){
            case TileColision::Solid:{
                hurtbox.y = start_y + 1 + SKIN_WIDTH;
                //player.vel.y = 0;

                switch(tile.type){
                    case TileType::None:
                    case TileType::Tree:
                    case TileType::Checkpoint:
                        break;
                    case TileType::Hazard:
                        world_respawn(world, player);
                        break;
                }

                break;
            }
            case TileColision::Air:
            case TileColision::Platform:
                break;
        }
    }

    start_y = hurtbox.y;
    end_y = hurtbox.y + hurtbox.height;

    for (int32_t x = start_x; x <= end_x; x++){
        TileId tile_id = world.map[end_y][x];
        auto& tile = tiles[tile_id];

        auto ground_colision = [&]{
            hurtbox.y = end_y - hurtbox.height - SKIN_WIDTH;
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
                        world_respawn(world, player);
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
                            world_respawn(world, player);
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
        player.pos.y += hurtbox.y - starting_hurtbox.y;
    }
}

bool world_can_item_be_placed_at(World& world, Vector2 pos, ItemId item_id){
    assert(world_contains_position(pos));

    if(world.map[pos.y][pos.x] != TileId::Air){
        return false;
    }

    Item item = global.items[item_id];
    switch(item.type){
        case ItemType::Dummy:
            return false;
        case ItemType::Tile:{
            bool colides_with_player = CheckCollisionRecs(
                move_rect_by_vector(PLAYER_HITBOX, world.player.pos),
                {floorf(pos.x), floorf(pos.y), 1, 1}
            );

            Tile tile = global.tiles[item.tile];

            return !colides_with_player || tile.colision != TileColision::Solid;
        }
        case ItemType::Seed:{
            const int32_t ground_y = pos.y + 1;
            if(ground_y < WORLD_HEIGHT){
                Tile ground = global.tiles[world.map[ground_y][pos.x]];
                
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

// Places an item if it can be
void world_place_item(World& world, Vector2 pos, ItemStack& stack){
    if(!world_can_item_be_placed_at(world, pos, stack.item_id)){
        return;
    }

    ItemType type = global.items[stack.item_id].type;

    assert(stack.valid());

    TileId tile_id{};

    switch(type){
        case ItemType::Tile:
            tile_id = global.items[stack.item_id].tile;
            stack.remove(1);
            world.map[pos.y][pos.x] = tile_id;
            break;
        case ItemType::Seed:{
            tile_id = global.items[stack.item_id].seed_of;
            stack.remove(1);
            world.map[pos.y][pos.x] = tile_id;
            world.trees[pos.y][pos.x] = make_tree_info(5);
            break;
        }
        case ItemType::Dummy:
            return;
    };
}

// Drops as much of an item as it can into a specified position in the world, returns if it dropped everything
bool world_drop_item(World& world, Vector2 pos, ItemStack& stack){
    if(!world_contains_position(pos)){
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

    if(!world_contains_position(pos)){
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
    assert(world_contains_position(pos));

    TileId tile_id = world.map[pos.y][pos.x];
    if(tile_id == TileId::Air){
        return;
    }

    world.map[pos.y][pos.x] = {};

    auto grow_end = world.trees[pos.y][pos.x].grow_end;
    if(global.tiles[tile_id].type == TileType::Tree && global.elapsed < grow_end){
        return;
    }

    auto dropped = roll_loot_table(global.loot[tile_id]);
    for(auto& stack : dropped){
        world_drop_item(world, pos, stack);
    }
}