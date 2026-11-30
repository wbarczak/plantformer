#include "Global.hpp"

void init_global(){
    global.assets = make_assets();
    global.screens = make_screens();
    global.tiles = make_tiles();
    global.items = make_items();
    global.loot = make_loot_tables();

    global.rng.seed(std::random_device{}());
}