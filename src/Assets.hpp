#pragma once

#include <cstdint>

#include <raylib.h>

#include "Constants.hpp"
#include "Tiles.hpp"
#include "Items.hpp"
#include "EnumArray.hpp"

struct Sprite{
    Texture tex{};
    Rectangle rect{};
};

using TileSpriteNormal = Sprite;

enum class TileSpriteType : uint8_t{
    Normal,
    Tree,
    SpecialTop,
    Attached,
    Checkpoint,
};

struct TileSprite{
    TileSpriteType type{};
    Texture tex{};
    union{
        struct Rectangle normal = {};
        struct {Rectangle just_planted{}, half_grown{}, fully_grown{}; ItemId grown_item{};} tree;
        struct {Rectangle top{}, normal{};} special_top;
        struct {Rectangle normal{}, up{}, down{}, left{}, right{};} attached;
        struct {Rectangle normal{}, active{};} checkpoint;
    }rects;
};

constexpr Rectangle inline make_spritesheet_source_rectangle(float x, float y){
    return {x * PIXELS_PER_TILE, y * PIXELS_PER_TILE, PIXELS_PER_TILE, PIXELS_PER_TILE};
}

constexpr Rectangle inline make_mini_spritesheet_source_rectangle(float x, float y){
    return {x * PIXELS_PER_MINI_ICON, y * PIXELS_PER_MINI_ICON, PIXELS_PER_MINI_ICON, PIXELS_PER_MINI_ICON};
}

struct Assets{
    Texture spritesheet{};
    Texture mini_icon_spritesheet{};

    Sprite player{};
    
    EnumArray<TileId, TileSprite, TILE_COUNT> tile_sprites;
    EnumArray<ItemId, Sprite, ITEM_COUNT> item_sprites;
    EnumArray<ItemId, Sprite, ITEM_COUNT> mini_icon_sprites;
};

Assets inline make_assets(){
    Assets assets;

    assets.spritesheet = LoadTexture(ASSETS "spritesheet.png");

    assets.player = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(3, 3),
    };

    auto make_tree_sprite = [&](ItemId item_id){
        return TileSprite{
            .type = TileSpriteType::Tree,
            .tex = assets.spritesheet,
            .rects{
                .tree = {
                    .just_planted = make_spritesheet_source_rectangle(3, 0),
                    .half_grown = make_spritesheet_source_rectangle(3, 1),
                    .fully_grown = make_spritesheet_source_rectangle(3, 2),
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
    assets.tile_sprites[TileId::TreeDirt] = make_tree_sprite(ItemId::TileDirt);
    assets.tile_sprites[TileId::Platform] = TileSprite{
        .type = TileSpriteType::Normal,
        .tex = assets.spritesheet,
        .rects{
            .normal = make_spritesheet_source_rectangle(1, 1)
        },
    };
    assets.tile_sprites[TileId::TreePlatform] = make_tree_sprite(ItemId::TilePlatform);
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
    assets.tile_sprites[TileId::TreeSpike] = make_tree_sprite(ItemId::TileSpike);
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
    assets.tile_sprites[TileId::TreeCheckpoint] = make_tree_sprite(ItemId::TileCheckpoint);

    Sprite seed_sprite{.tex = assets.spritesheet, .rect = make_spritesheet_source_rectangle(2, 3)};

    assets.item_sprites[ItemId::Air] = {};
    assets.item_sprites[ItemId::TileDirt] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 2)
    };
    assets.item_sprites[ItemId::SeedTileDirt] = seed_sprite;
    assets.item_sprites[ItemId::TilePlatform] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(1, 1)
    };
    assets.item_sprites[ItemId::SeedTilePlatform] = seed_sprite;
    assets.item_sprites[ItemId::TileSpike] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(0, 0)
    };
    assets.item_sprites[ItemId::SeedTileSpike] = seed_sprite;
    assets.item_sprites[ItemId::TileCheckpoint] = Sprite{
        .tex = assets.spritesheet,
        .rect = make_spritesheet_source_rectangle(2, 1)
    };
    assets.item_sprites[ItemId::SeedTileCheckpoint] = seed_sprite;

    assets.mini_icon_spritesheet = LoadTexture(ASSETS "mini_icons.png");
    Sprite seed_mini_sprite{.tex = assets.mini_icon_spritesheet, .rect = make_mini_spritesheet_source_rectangle(0, 1)};

    assets.mini_icon_sprites[ItemId::Air] = {};
    assets.mini_icon_sprites[ItemId::TileDirt] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(2, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedTileDirt] = seed_mini_sprite;
    assets.mini_icon_sprites[ItemId::TilePlatform] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(1, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedTilePlatform] = seed_mini_sprite;
    assets.mini_icon_sprites[ItemId::TileSpike] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(0, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedTileSpike] = seed_mini_sprite;
    assets.mini_icon_sprites[ItemId::TileCheckpoint] = Sprite{
        .tex = assets.mini_icon_spritesheet,
        .rect = make_mini_spritesheet_source_rectangle(3, 0)
    };
    assets.mini_icon_sprites[ItemId::SeedTileCheckpoint] = seed_mini_sprite;
    
    return assets;
}