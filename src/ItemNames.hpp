#pragma once

#include "ItemId.hpp"
#include "EnumArray.hpp"
#include "TileId.hpp"

using ItemNames = EnumArray<ItemId, const char*, ITEM_COUNT>;

ItemNames constexpr make_item_names(){
    ItemNames names;

    names[ItemId::Air] = "";
    names[ItemId::Dirt] = "Dirt";
    names[ItemId::SeedDirt] = "Dirt Seed";
    names[ItemId::WoodenPlatform] = "Wooden Platform";
    names[ItemId::SeedWoodenPlatform] = "Wooden Platform Seed";
    names[ItemId::IronSpike] = "Iron Spike";
    names[ItemId::SeedIronSpike] = "Iron Spike Seed";
    names[ItemId::FlowerCheckpoint] = "Flower Checkpoint";
    names[ItemId::SeedFlowerCheckpoint] = "Flower Checkpoint Seed";
    names[ItemId::BlackBlock] = "Black Tile";
    names[ItemId::SeedBlackBlock] = "Black Tile Seed";
    names[ItemId::DarkBlueBlock] = "Dark Blue Tile";
    names[ItemId::SeedDarkBlueBlock] = "Dark Blue Tile Seed";
    names[ItemId::DarkGreenBlock] = "Dark Green Tile";
    names[ItemId::SeedDarkGreenBlock] = "Dark Green Tile Seed";
    names[ItemId::TurquoiseBlock] = "Turquoise Tile";
    names[ItemId::SeedTurquoiseBlock] = "Turquoise Tile Seed";
    names[ItemId::DarkRedBlock] = "Dark Red Tile";
    names[ItemId::SeedDarkRedBlock] = "Dark Red Tile Seed";
    names[ItemId::PurpleBlock] = "Purple Tile";
    names[ItemId::SeedPurpleBlock] = "Purple Tile Seed";
    names[ItemId::OrangeBlock] = "Orange Tile";
    names[ItemId::SeedOrangeBlock] = "Orange Tile Seed";
    names[ItemId::GrayBlock] = "Gray Tile";
    names[ItemId::SeedGrayBlock] = "Gray Tile Seed";
    names[ItemId::LilacBlock] = "Lilac Tile";
    names[ItemId::SeedLilacBlock] = "Lilac Tile Seed";
    names[ItemId::BlueBlock] = "Blue Tile";
    names[ItemId::SeedBlueBlock] = "Blue Tile Seed";
    names[ItemId::GreenBlock] = "Green Tile";
    names[ItemId::SeedGreenBlock] = "Green Tile Seed";
    names[ItemId::CyanBlock] = "Cyan Tile";
    names[ItemId::SeedCyanBlock] = "Cyan Tile Seed";
    names[ItemId::RedBlock] = "Red Tile";
    names[ItemId::SeedRedBlock] = "Red Tile Seed";
    names[ItemId::PinkBlock] = "Pink Tile";
    names[ItemId::SeedPinkBlock] = "Pink Tile Seed";
    names[ItemId::YellowBlock] = "Yellow Tile";
    names[ItemId::SeedYellowBlock] = "Yellow Tile Seed";
    names[ItemId::WhiteBlock] = "White Tile";
    names[ItemId::SeedWhiteBlock] = "White Tile Seed";
    names[ItemId::Foliage] = "Foliage";
    names[ItemId::SeedFoliage] = "Foliage Seed";
    names[ItemId::Log] = "Log";
    names[ItemId::SeedLog] = "Log Seed";
    names[ItemId::Grass] = "Grass";
    names[ItemId::SeedGrass] = "Grass Seed";
    names[ItemId::Stone] = "Stone";
    names[ItemId::SeedStone] = "Stone Seed";
    names[ItemId::Rose] = "Rose";
    names[ItemId::SeedRose] = "Rose Seed";
    names[ItemId::Daisy] = "Daisy";
    names[ItemId::SeedDaisy] = "Daisy Seed";
    names[ItemId::Wood] = "Wood",
    names[ItemId::SeedWood] = "Seed Wood";
    names[ItemId::Brick] = "Brick";
    names[ItemId::SeedBrick] = "Brick Seed";
    names[ItemId::Sunflower] = "Sunflower",
    names[ItemId::SeedSunflower] = "Sunflower Seed";
    names[ItemId::Water] = "Water",
    names[ItemId::SeedWater] = "Water Seed";

    names.check();

    return names;
}