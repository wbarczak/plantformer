#pragma once

#include <cstdint>

#include <raylib.h>

#include "Tiles.hpp"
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
        struct {Rectangle grow_0{}, grow_1{}, grow_2{}, grow_3{}, grow_4{}, grow_5{}; Color tint = WHITE; ItemId grown_item{};} tree;
        struct {Rectangle top{}, normal{};} special_top;
        struct {Rectangle normal{}, up{}, down{}, left{}, right{};} attached;
        struct {Rectangle normal{}, active{};} checkpoint;
    }rects;
};

struct Assets{
    Texture spritesheet{};
    Texture mini_icon_spritesheet{};

    Sprite player{};
    
    EnumArray<TileId, TileSprite, TILE_COUNT> tile_sprites;
    EnumArray<ItemId, Sprite, ITEM_COUNT> item_sprites;
    EnumArray<ItemId, Sprite, ITEM_COUNT> mini_icon_sprites;

    void init(this Assets& assets);
};