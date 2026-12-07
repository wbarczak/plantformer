#include "Assets.hpp"

#include "Constants.hpp"
#include "ItemId.hpp"

void Assets::init(this Assets& assets){
    assets.spritesheet = LoadTexture(ASSETS "spritesheet.png");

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
    assets.tile_sprites[TileId::TreeDirt] = make_tree_sprite(ItemId::Dirt, COLOR.DIRT);
    assets.tile_sprites[TileId::Platform] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(1, 1)
        },
    };
    assets.tile_sprites[TileId::TreePlatform] = make_tree_sprite(ItemId::Platform, COLOR.WOODEN_PLATFORM);
    assets.tile_sprites[TileId::Spike] = TileSprite{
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
    assets.tile_sprites[TileId::TreeSpike] = make_tree_sprite(ItemId::Spike, COLOR.IRON_SPIKE);
    assets.tile_sprites[TileId::Checkpoint] = TileSprite{
        .type = TileSpriteType::Checkpoint,
        .tex = assets.spritesheet,
        .rects{
            .checkpoint{
                .normal = make_spritesheet_source_rectangle(2, 0),
                .active = make_spritesheet_source_rectangle(2, 1),
            }
        }
    };
    assets.tile_sprites[TileId::TreeCheckpoint] = make_tree_sprite(ItemId::Checkpoint, COLOR.FLOWER_CHECKPOINT);

    assets.item_sprites[ItemId::Air] = {};
    assets.item_sprites[ItemId::Dirt] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 2),
    };
    assets.item_sprites[ItemId::SeedDirt] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 5),
    };
    assets.item_sprites[ItemId::Platform] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 1),
    };
    assets.item_sprites[ItemId::SeedPlatform] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 6),
    };
    assets.item_sprites[ItemId::Spike] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 0),
    };
    assets.item_sprites[ItemId::SeedSpike] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 4),
    };
    assets.item_sprites[ItemId::Checkpoint] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(2, 1),
    };
    assets.item_sprites[ItemId::SeedCheckpoint] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 7),
    };
}