#include "Assets.hpp"

#include "Constants.hpp"
#include "ItemId.hpp"

Rectangle constexpr static make_spritesheet_source_rectangle(float x, float y){
    return Rectangle{x * PIXELS_PER_TILE, y * PIXELS_PER_TILE, PIXELS_PER_TILE, PIXELS_PER_TILE};
}

Rectangle constexpr static make_mini_spritesheet_source_rectangle(float x, float y){
    return Rectangle{x * PIXELS_PER_MINI_ICON, y * PIXELS_PER_MINI_ICON, PIXELS_PER_MINI_ICON, PIXELS_PER_MINI_ICON};
}

void Assets::init(this Assets& assets){
    assets.spritesheet = LoadTexture(ASSETS "spritesheet.png");

    assets.player = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(3, 3),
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

    auto make_seed_sprite = [&](ItemId item_id, Color tint){
        return ItemSprite{
            .type = ItemSpriteType::Seed,
            .tex = assets.spritesheet,
            .rects = {
                .seed = {
                    .seed = make_spritesheet_source_rectangle(2, 3),
                    .mini_item = item_id,
                    .tint = tint,
                },
            },
        };
    };

    assets.item_sprites[ItemId::Air] = {};
    assets.item_sprites[ItemId::Dirt] = ItemSprite{
        .tex = assets.spritesheet,
        .rects = {.normal = make_spritesheet_source_rectangle(1, 2)},
    };
    assets.item_sprites[ItemId::SeedDirt] = make_seed_sprite(ItemId::Dirt, COLOR.DIRT);
    assets.item_sprites[ItemId::Platform] = ItemSprite{
        .tex = assets.spritesheet,
        .rects = {.normal = make_spritesheet_source_rectangle(1, 1)},
    };
    assets.item_sprites[ItemId::SeedPlatform] = make_seed_sprite(ItemId::Platform, COLOR.WOODEN_PLATFORM);
    assets.item_sprites[ItemId::Spike] = ItemSprite{
        .tex = assets.spritesheet,
        .rects = {.normal = make_spritesheet_source_rectangle(0, 0)},
    };
    assets.item_sprites[ItemId::SeedSpike] = make_seed_sprite(ItemId::Spike, COLOR.IRON_SPIKE);
    assets.item_sprites[ItemId::Checkpoint] = ItemSprite{
        .tex = assets.spritesheet,
        .rects = {.normal = make_spritesheet_source_rectangle(2, 1)},
    };
    assets.item_sprites[ItemId::SeedCheckpoint] = make_seed_sprite(ItemId::Checkpoint, COLOR.FLOWER_CHECKPOINT);

    assets.mini_icon_spritesheet = LoadTexture(ASSETS "mini_icons.png");

    auto make_mini_seed_sprite = [&](Color tint){
        return Sprite{.tex = assets.mini_icon_spritesheet, .rect = make_mini_spritesheet_source_rectangle(0, 1), .tint = tint};
    };

    assets.mini_icon_sprites[ItemId::Air] = {};
    assets.mini_icon_sprites[ItemId::Dirt] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(2, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedDirt] = make_mini_seed_sprite(COLOR.DIRT);
    assets.mini_icon_sprites[ItemId::Platform] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(1, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedPlatform] = make_mini_seed_sprite(COLOR.WOODEN_PLATFORM);
    assets.mini_icon_sprites[ItemId::Spike] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(0, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedSpike] = make_mini_seed_sprite(COLOR.IRON_SPIKE);
    assets.mini_icon_sprites[ItemId::Checkpoint] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(3, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedCheckpoint] = make_mini_seed_sprite(COLOR.FLOWER_CHECKPOINT);
}