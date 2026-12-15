#pragma once

#include <random>

#include "Screens.hpp"
#include "Assets.hpp"
#include "Tiles.hpp"
#include "Input.hpp"
#include "Items.hpp"
#include "LootTables.hpp"
#include "ItemNames.hpp"
#include "Combinations.hpp"

inline struct Global{
    Assets assets;
    
    static constexpr Screens screens = make_screens();
    ScreenId active_screen_id = ScreenId::Game;
    float elapsed{};

    static constexpr Tiles tiles = make_tiles();
    static constexpr Items items = make_items();
    static constexpr ItemNames item_names = make_item_names();
    static constexpr Combinations combinations = make_combinations();

    static constexpr LootTables loot = make_loot_tables();

    Input input;

    std::mt19937 rng;

    void init(this Global& global){
        global.assets.init();
        global.rng.seed(std::random_device{}());
    }
}global;