#pragma once

#include <random>

#include "Screens.hpp"
#include "Assets.hpp"
#include "Tiles.hpp"
#include "Input.hpp"
#include "Items.hpp"
#include "LootTables.hpp"

inline struct Global{
    Assets assets;
    
    Screens screens;
    ScreenId active_screen_id = ScreenId::Game;
    float elapsed{};

    Tiles tiles;
    Items items;

    LootTables loot;

    Input input;

    std::mt19937 rng;

    Rectangle render_texture_destination_rectangle{};
}global;

void inline init_global(){
    global.assets = make_assets();
    global.screens = make_screens();
    global.tiles = make_tiles();
    global.items = make_items();
    global.loot = make_loot_tables();

    global.rng.seed(std::random_device{}());
}