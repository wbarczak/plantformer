#pragma once

#include <array>

#include "ItemId.hpp"
#include "TileId.hpp"

struct Combination{
    TileId ingredient1{}, ingredient2{}, result{};
};

auto constexpr make_combinations(){
    Combination temp_combinations[] = {
        {TileId::TreeDirt, TileId::TreeStone, TileId::TreeBrick},
        {TileId::TreeDirt, TileId::TreeLog, TileId::TreeWood},
        {TileId::TreeWood, TileId::TreeLog, TileId::TreeWoodenPlatform},
        {TileId::TreeDaisy, TileId::TreeRose, TileId::TreeSunflower},
        {TileId::TreeBrick, TileId::TreeDaisy, TileId::TreeWhiteBlock},
        {TileId::TreeBrick, TileId::TreeRose, TileId::TreeRedBlock},
        {TileId::TreeBrick, TileId::TreeStone, TileId::TreeBlackBlock},
        {TileId::TreeBrick, TileId::TreeFoliage, TileId::TreeDarkGreenBlock},
        {TileId::TreeBrick, TileId::TreeSunflower, TileId::TreeYellowBlock},
        {TileId::TreeYellowBlock, TileId::TreeRedBlock, TileId::TreeOrangeBlock},
        {TileId::TreeWhiteBlock, TileId::TreeDarkGreenBlock, TileId::TreeGreenBlock},
        {TileId::TreeWhiteBlock, TileId::TreeBlackBlock, TileId::TreeGrayBlock},
        {TileId::TreeBlackBlock, TileId::TreeRedBlock, TileId::TreeDarkRedBlock},
        {TileId::TreeRedBlock, TileId::TreeWhiteBlock, TileId::TreePinkBlock},
        {TileId::TreePinkBlock, TileId::TreeBlackBlock, TileId::TreePurpleBlock},
        {TileId::TreeWhiteBlock, TileId::TreePinkBlock, TileId::TreeLilacBlock},
    };

    std::array<Combination, sizeof(temp_combinations) / sizeof(Combination)> combinations;

    for(size_t i{}; i < combinations.size(); i++){
        combinations[i] = temp_combinations[i];
    }

    return combinations;
}

using Combinations = decltype(make_combinations());