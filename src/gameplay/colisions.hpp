#pragma once

#include <cstdint>
#include <cmath>

#include <raylib.h>

#include "../Global.hpp"
#include "../World.hpp"
#include "../Constants.hpp"
#include "commands.hpp"

void inline colisions_x(const TileMap& map, Player& player){
    const auto& tiles = global.tiles;
    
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
        TileId tile_id = map[y][start_x];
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
                        respawn(map, player);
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
        TileId tile_id = map[y][end_x];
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
                        respawn(map, player);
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

void inline colisions_y(const TileMap& map, Player& player){
    const auto& tiles = global.tiles;
    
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
        TileId tile_id = map[start_y][x];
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
                        respawn(map, player);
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
        TileId tile_id = map[end_y][x];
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
                        respawn(map, player);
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
                            respawn(map, player);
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