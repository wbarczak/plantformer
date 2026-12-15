#include "Assets.hpp"

#include "Constants.hpp"
#include "ItemId.hpp"
#include "TileId.hpp"
#include "raylib.h"

void Assets::init(this Assets& assets){
    assets.spritesheet = LoadTexture(ASSETS "spritesheet.png");
    assets.background = LoadTexture(ASSETS "backgrounds/nature_3/orig.png");

    auto make_spritesheet_source_rectangle = [](float x, float y){
        return Rectangle{x * PIXELS_PER_TILE, y * PIXELS_PER_TILE, PIXELS_PER_TILE, PIXELS_PER_TILE};
    };

    assets.player = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(3, 3),
    };
    assets.dropped_outline = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(3, 0),
    };
    assets.grown_outline = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(3, 1),
    };
    assets.place_indicator = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(3, 2),
    };

    auto make_tree_sprite = [&](ItemId item_id, Color tint){
        return TileSprite{
            .type = TileSpriteType::Tree,
            .tex = assets.spritesheet,
            .rects{
                .tree = {
                    .grow_0 = make_spritesheet_source_rectangle(7, 0),
                    .grow_1 = make_spritesheet_source_rectangle(7, 1),
                    .grow_2 = make_spritesheet_source_rectangle(7, 2),
                    .grow_3 = make_spritesheet_source_rectangle(7, 3),
                    .grow_4 = make_spritesheet_source_rectangle(7, 4),
                    .grow_5 = make_spritesheet_source_rectangle(7, 5),
                    .tint = tint,
                    .grown_item = item_id,
                }
            },
        };
    };

    assets.tile_sprites[TileId::Air] = {};
    assets.tile_sprites[TileId::Dirt] = TileSprite{
        .type = TileSpriteType::SpecialTop,
        .tex = assets.spritesheet,
        .rects{
            .special_top = {
                .top = make_spritesheet_source_rectangle(1, 2),
                .normal = make_spritesheet_source_rectangle(1, 3),
            }
        },
    };
    assets.tile_sprites[TileId::TreeDirt] = make_tree_sprite(ItemId::Dirt, ORANGE);
    assets.tile_sprites[TileId::WoodenPlatform] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(1, 1)
        },
    };
    assets.tile_sprites[TileId::TreeWoodenPlatform] = make_tree_sprite(ItemId::WoodenPlatform, BLUE);
    assets.tile_sprites[TileId::IronSpike] = TileSprite{
        .type = TileSpriteType::Attached,
        .tex = assets.spritesheet,
        .rects{
            .attached = {
                .normal = make_spritesheet_source_rectangle(1, 0),
                .up = make_spritesheet_source_rectangle(0, 0),
                .down = make_spritesheet_source_rectangle(0, 2),
                .left = make_spritesheet_source_rectangle(0, 3),
                .right = make_spritesheet_source_rectangle(0, 1),
            }
        },
    };
    assets.tile_sprites[TileId::TreeIronSpike] = make_tree_sprite(ItemId::IronSpike, WHITE);
    assets.tile_sprites[TileId::FlowerCheckpoint] = TileSprite{
        .type = TileSpriteType::Checkpoint,
        .tex = assets.spritesheet,
        .rects{
            .checkpoint{
                .normal = make_spritesheet_source_rectangle(2, 0),
                .active = make_spritesheet_source_rectangle(2, 1),
            }
        }
    };
    assets.tile_sprites[TileId::TreeFlowerCheckpoint] = make_tree_sprite(ItemId::FlowerCheckpoint, YELLOW);
    assets.tile_sprites[TileId::BlackBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 0)
        },
    };
    assets.tile_sprites[TileId::TreeBlackBlock] = make_tree_sprite(ItemId::BlackBlock, DARKGRAY);
    assets.tile_sprites[TileId::DarkBlueBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 1)
        },
    };
    assets.tile_sprites[TileId::TreeDarkBlueBlock] = make_tree_sprite(ItemId::DarkBlueBlock, DARKBLUE);
    assets.tile_sprites[TileId::DarkGreenBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 2)
        },
    };
    assets.tile_sprites[TileId::TreeDarkGreenBlock] = make_tree_sprite(ItemId::DarkGreenBlock, DARKGREEN);
    assets.tile_sprites[TileId::TurquoiseBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 3)
        },
    };
    assets.tile_sprites[TileId::TreeTurquoiseBlock] = make_tree_sprite(ItemId::TurquoiseBlock, GREEN);
    assets.tile_sprites[TileId::DarkRedBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 4)
        },
    };
    assets.tile_sprites[TileId::TreeDarkRedBlock] = make_tree_sprite(ItemId::DarkRedBlock, RED);
    assets.tile_sprites[TileId::PurpleBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 5)
        },
    };
    assets.tile_sprites[TileId::TreePurpleBlock] = make_tree_sprite(ItemId::PurpleBlock, PURPLE);
    assets.tile_sprites[TileId::OrangeBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 6)
        },
    };
    assets.tile_sprites[TileId::TreeOrangeBlock] = make_tree_sprite(ItemId::OrangeBlock, ORANGE);
    assets.tile_sprites[TileId::GrayBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(8, 7)
        },
    };
    assets.tile_sprites[TileId::TreeGrayBlock] = make_tree_sprite(ItemId::GrayBlock, GRAY);
    assets.tile_sprites[TileId::LilacBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 0)
        },
    };
    assets.tile_sprites[TileId::TreeLilacBlock] = make_tree_sprite(ItemId::LilacBlock, PURPLE);
    assets.tile_sprites[TileId::BlueBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 1)
        },
    };
    assets.tile_sprites[TileId::TreeBlueBlock] = make_tree_sprite(ItemId::BlueBlock, BLUE);
    assets.tile_sprites[TileId::GreenBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 2)
        },
    };
    assets.tile_sprites[TileId::TreeGreenBlock] = make_tree_sprite(ItemId::GreenBlock, GREEN);
    assets.tile_sprites[TileId::CyanBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 3)
        },
    };
    assets.tile_sprites[TileId::TreeCyanBlock] = make_tree_sprite(ItemId::CyanBlock, SKYBLUE);
    assets.tile_sprites[TileId::RedBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 4)
        },
    };
    assets.tile_sprites[TileId::TreeRedBlock] = make_tree_sprite(ItemId::RedBlock, RED);
    assets.tile_sprites[TileId::PinkBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 5)
        },
    };
    assets.tile_sprites[TileId::TreePinkBlock] = make_tree_sprite(ItemId::PinkBlock, PINK);
    assets.tile_sprites[TileId::YellowBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 6)
        },
    };
    assets.tile_sprites[TileId::TreeYellowBlock] = make_tree_sprite(ItemId::YellowBlock, YELLOW);
    assets.tile_sprites[TileId::WhiteBlock] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(10, 7)
        },
    };
    assets.tile_sprites[TileId::TreeWhiteBlock] = make_tree_sprite(ItemId::WhiteBlock, WHITE);
    assets.tile_sprites[TileId::Foliage] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 0)
        },
    };
    assets.tile_sprites[TileId::TreeFoliage] = make_tree_sprite(ItemId::Foliage, GREEN);
    assets.tile_sprites[TileId::Log] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 1)
        },
    };
    assets.tile_sprites[TileId::TreeLog] = make_tree_sprite(ItemId::Log, ORANGE);
    assets.tile_sprites[TileId::Grass] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 2)
        },
    };
    assets.tile_sprites[TileId::TreeGrass] = make_tree_sprite(ItemId::Grass, GREEN);
    assets.tile_sprites[TileId::Stone] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 3)
        },
    };
    assets.tile_sprites[TileId::TreeStone] = make_tree_sprite(ItemId::Stone, GRAY);
    assets.tile_sprites[TileId::Rose] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 4)
        },
    };
    assets.tile_sprites[TileId::TreeRose] = make_tree_sprite(ItemId::Rose, RED);
    assets.tile_sprites[TileId::Daisy] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 5)
        },
    };
    assets.tile_sprites[TileId::TreeDaisy] = make_tree_sprite(ItemId::Daisy, WHITE);
    assets.tile_sprites[TileId::Wood] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 6)
        },
    };
    assets.tile_sprites[TileId::TreeWood] = make_tree_sprite(ItemId::Wood, ORANGE);
    assets.tile_sprites[TileId::Brick] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 7)
        },
    };
    assets.tile_sprites[TileId::TreeBrick] = make_tree_sprite(ItemId::Brick, RED);
    assets.tile_sprites[TileId::Sunflower] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(4, 8)
        },
    };
    assets.tile_sprites[TileId::TreeSunflower] = make_tree_sprite(ItemId::Sunflower, YELLOW);
    assets.tile_sprites[TileId::Water] = TileSprite{
        .type = TileSpriteType::SpecialTop,
        .tex = assets.spritesheet,
        .rects{
            .special_top = {
                .top = make_spritesheet_source_rectangle(1, 4),
                .normal = make_spritesheet_source_rectangle(1, 5),
            }
        },
    };
    assets.tile_sprites[TileId::TreeWater] = make_tree_sprite(ItemId::Water, SKYBLUE);

    assets.item_sprites[ItemId::Air] = {};
    assets.item_sprites[ItemId::Dirt] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 2),
    };
    assets.item_sprites[ItemId::SeedDirt] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 5),
    };
    assets.item_sprites[ItemId::WoodenPlatform] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 1),
    };
    assets.item_sprites[ItemId::SeedWoodenPlatform] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 6),
    };
    assets.item_sprites[ItemId::IronSpike] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 0),
    };
    assets.item_sprites[ItemId::SeedIronSpike] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 4),
    };
    assets.item_sprites[ItemId::FlowerCheckpoint] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(2, 1),
    };
    assets.item_sprites[ItemId::SeedFlowerCheckpoint] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 7),
    };
    assets.item_sprites[ItemId::BlackBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 0),
    };
    assets.item_sprites[ItemId::SeedBlackBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 0),
    };
    assets.item_sprites[ItemId::DarkBlueBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 1),
    };
    assets.item_sprites[ItemId::SeedDarkBlueBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 1),
    };
    assets.item_sprites[ItemId::DarkGreenBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 2),
    };
    assets.item_sprites[ItemId::SeedDarkGreenBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 2),
    };
    assets.item_sprites[ItemId::TurquoiseBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 3),
    };
    assets.item_sprites[ItemId::SeedTurquoiseBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 3),
    };
    assets.item_sprites[ItemId::DarkRedBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 4),
    };
    assets.item_sprites[ItemId::SeedDarkRedBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 4),
    };
    assets.item_sprites[ItemId::PurpleBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 5),
    };
    assets.item_sprites[ItemId::SeedPurpleBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 5),
    };
    assets.item_sprites[ItemId::OrangeBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 6),
    };
    assets.item_sprites[ItemId::SeedOrangeBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 6),
    };
    assets.item_sprites[ItemId::GrayBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(8, 7),
    };
    assets.item_sprites[ItemId::SeedGrayBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(9, 7),
    };
    assets.item_sprites[ItemId::LilacBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 0),
    };
    assets.item_sprites[ItemId::SeedLilacBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 0),
    };
    assets.item_sprites[ItemId::BlueBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 1),
    };
    assets.item_sprites[ItemId::SeedBlueBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 1),
    };
    assets.item_sprites[ItemId::GreenBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 2),
    };
    assets.item_sprites[ItemId::SeedGreenBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 2),
    };
    assets.item_sprites[ItemId::CyanBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 3),
    };
    assets.item_sprites[ItemId::SeedCyanBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 3),
    };
    assets.item_sprites[ItemId::RedBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 4),
    };
    assets.item_sprites[ItemId::SeedRedBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 4),
    };
    assets.item_sprites[ItemId::PinkBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 5),
    };
    assets.item_sprites[ItemId::SeedPinkBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 5),
    };
    assets.item_sprites[ItemId::YellowBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 6),
    };
    assets.item_sprites[ItemId::SeedYellowBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 6),
    };
    assets.item_sprites[ItemId::WhiteBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(10, 7),
    };
    assets.item_sprites[ItemId::SeedWhiteBlock] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(11, 7),
    };
    assets.item_sprites[ItemId::Foliage] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 0),
    };
    assets.item_sprites[ItemId::SeedFoliage] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 0),
    };
    assets.item_sprites[ItemId::Log] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 1),
    };
    assets.item_sprites[ItemId::SeedLog] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 1),
    };
    assets.item_sprites[ItemId::Grass] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 2),
    };
    assets.item_sprites[ItemId::SeedGrass] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 2),
    };
    assets.item_sprites[ItemId::Stone] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 3),
    };
    assets.item_sprites[ItemId::SeedStone] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 3),
    };
    assets.item_sprites[ItemId::Rose] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 4),
    };
    assets.item_sprites[ItemId::SeedRose] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 4),
    };
    assets.item_sprites[ItemId::Daisy] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 5),
    };
    assets.item_sprites[ItemId::SeedDaisy] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 5),
    };
    assets.item_sprites[ItemId::Wood] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 6),
    };
    assets.item_sprites[ItemId::SeedWood] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 6),
    };
    assets.item_sprites[ItemId::Brick] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 7),
    };
    assets.item_sprites[ItemId::SeedBrick] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 7),
    };
    assets.item_sprites[ItemId::Sunflower] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(4, 8),
    };
    assets.item_sprites[ItemId::SeedSunflower] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(5, 8),
    };
    assets.item_sprites[ItemId::Water] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 4),
    };
    assets.item_sprites[ItemId::SeedWater] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 6),
    };
}