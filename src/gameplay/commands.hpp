#pragma once

#include "../World.hpp"
#include "../Constants.hpp"

void inline respawn(const TileMap& map, Player& player){
    player.respawning = true;
    if(map[player.spawnpoint.y][player.spawnpoint.x] == TileId::Checkpoint){
        player.pos.x = player.spawnpoint.x + .5;
        player.pos.y = player.spawnpoint.y + 1 - SKIN_WIDTH;
    }
    else{
        player.pos = {};
    }
    player.vel = {};
}