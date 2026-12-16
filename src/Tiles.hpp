#pragma once

#include "ItemId.hpp"
#include "TileId.hpp"
#include "EnumArray.hpp"

enum class TileColision : uint8_t{
    Air,
    Solid,
    Platform,
};

enum class TileType : uint8_t{
    None,
    Tree,
    Hazard,
    Checkpoint,
    Liquid,
};

struct Tile{
    TileColision colision{};
    TileType type{};
    float growth_time{};
};

using Tiles = EnumArray<TileId, Tile, TILE_COUNT>;

Tiles constexpr make_tiles(){
    Tiles tiles;

    tiles[TileId::Air] = {};
    tiles[TileId::Dirt].colision = TileColision::Solid;
    tiles[TileId::TreeDirt] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::WoodenPlatform].colision = TileColision::Platform;
    tiles[TileId::TreeWoodenPlatform] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::IronSpike]= Tile{.colision = TileColision::Solid, .type = TileType::Hazard};
    tiles[TileId::TreeIronSpike] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::FlowerCheckpoint].type = TileType::Checkpoint;
    tiles[TileId::TreeFlowerCheckpoint] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::BlackBlock].colision = TileColision::Solid;
    tiles[TileId::TreeBlackBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::DarkBlueBlock].colision = TileColision::Solid;
    tiles[TileId::TreeDarkBlueBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::DarkGreenBlock].colision = TileColision::Solid;
    tiles[TileId::TreeDarkGreenBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::TurquoiseBlock].colision = TileColision::Solid;
    tiles[TileId::TreeTurquoiseBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::DarkRedBlock].colision = TileColision::Solid;
    tiles[TileId::TreeDarkRedBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::PurpleBlock].colision = TileColision::Solid;
    tiles[TileId::TreePurpleBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::OrangeBlock].colision = TileColision::Solid;
    tiles[TileId::TreeOrangeBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::GrayBlock].colision = TileColision::Solid;
    tiles[TileId::TreeGrayBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::LilacBlock].colision = TileColision::Solid;
    tiles[TileId::TreeLilacBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::BlueBlock].colision = TileColision::Solid;
    tiles[TileId::TreeBlueBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::GreenBlock].colision = TileColision::Solid;
    tiles[TileId::TreeGreenBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::CyanBlock].colision = TileColision::Solid;
    tiles[TileId::TreeCyanBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::RedBlock].colision = TileColision::Solid;
    tiles[TileId::TreeRedBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::PinkBlock].colision = TileColision::Solid;
    tiles[TileId::TreePinkBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::YellowBlock].colision = TileColision::Solid;
    tiles[TileId::TreeYellowBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::WhiteBlock].colision = TileColision::Solid;
    tiles[TileId::TreeWhiteBlock] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Foliage].colision = TileColision::Solid;
    tiles[TileId::TreeFoliage] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Log].colision = TileColision::Solid;
    tiles[TileId::TreeLog] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Grass] = {};
    tiles[TileId::TreeGrass] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Stone].colision = TileColision::Solid;
    tiles[TileId::TreeStone] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Rose] = {};
    tiles[TileId::TreeRose] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Daisy] = {};
    tiles[TileId::TreeDaisy] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Wood].colision = TileColision::Solid;
    tiles[TileId::TreeWood] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Brick].colision = TileColision::Solid;
    tiles[TileId::TreeBrick] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Sunflower] = {};
    tiles[TileId::TreeSunflower] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };
    tiles[TileId::Water].type = TileType::Liquid;
    tiles[TileId::TreeWater] = Tile{
        .type = TileType::Tree,
        .growth_time = 30,
    };

    tiles.check();

    return tiles;
}