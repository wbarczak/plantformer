#pragma once

#include <array>

#include "TileId.hpp"

struct Combination{
    TileId ingredient1{}, ingredient2{}, result{};
};

auto constexpr make_combinations(){
    Combination temp_combinations[] = {
        {TileId::TreeGrass, TileId::TreeFoliage, TileId::TreeFlowerCheckpoint},
    };

    std::array<Combination, sizeof(temp_combinations) / sizeof(Combination)> combinations;

    for(size_t i{}; i < combinations.size(); i++){
        combinations[i] = temp_combinations[i];
    }

    return combinations;
}

using Combinations = decltype(make_combinations());