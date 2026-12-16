#include "game.hpp"

#include <cmath>
#include <algorithm>
#include <string>

#include <raylib.h>
#include <raymath.h>

#include "Assets.hpp"
#include "Global.hpp"
#include "ItemId.hpp"
#include "TileId.hpp"
#include "Tiles.hpp"
#include "World.hpp"
#include "Constants.hpp"
#include "math_helpers.hpp"
#include "Inventory.hpp"

static struct GameData{
    World world;
    Camera2D cam{.offset{static_cast<float>(WINDOW_WIDTH) / 2, static_cast<float>(WINDOW_HEIGHT) / 2}, .zoom = ZOOM_STARTING};

    Inventory inv;
    int32_t selected{};
    bool inv_on{};
    ItemStack mouse{};

    bool hovering{};
    size_t hovered_index{};
}game;

static constexpr int32_t OFFSET_BETWEEN_SLOTS = 2;

bool static within_range(int32_t x, int32_t y){
    // This is probably overcomplicated but I was tired while working on it and it works

    auto& world = game.world;
    const auto coords = RectCoords::make(move_rect_by_vector(PLAYER_HITBOX, world.player.pos));
    return ((x <= floorf(coords.min_x) && x - floorf(coords.min_x) >= -PLAYER_RANGE.x) || (x >= floorf(coords.max_x) && x - floorf(coords.max_x) <= PLAYER_RANGE.x))
        && ((y <= floorf(coords.min_y) && y - floorf(coords.min_y) >= -PLAYER_RANGE.y) || (y >= floorf(coords.max_y) && y - floorf(coords.max_y) <= PLAYER_RANGE.y));
}

bool static within_range(Vector2 pos){
    return within_range(pos.x, pos.y);
}

void game_on_enter(){
    game.world = World::make();
    game.inv = Inventory::make();
}

void game_on_exit(){
    
}

void game_update(){
    const auto& input = global.input;
    auto& world = game.world;

    if(input.jump_pressed){
        world.player.jump_buffer.restart();
        world.player.jumped = false;
    }

    if(input.toggle_inventory){
        game.inv_on = !game.inv_on;
        if(!game.inv_on){
            bool break_out{};
            for(size_t y{}; y < PLAYER_INVENTORY_Y; y++){
                for(size_t x{}; x < PLAYER_INVENTORY_X; x++){
                    auto& item = game.inv[y * PLAYER_INVENTORY_X + x];
                    if(item.item_id == ItemId::Air){
                        item = game.mouse;
                        game.mouse = {};
                        break_out = true;
                        break;
                    }
                }
                if(break_out){
                    break;
                }
            }
        }
    }

    game.hovering = false;
    bool clicked_inv{};
    const int32_t inv_rows_to_display = game.inv_on? PLAYER_INVENTORY_Y : 1;
    Rectangle slot_rect{.width = PIXELS_PER_TILE, .height = PIXELS_PER_TILE};
    const int32_t which_x = static_cast<int32_t>(input.mouse.x) / (static_cast<int32_t>(PIXELS_PER_TILE) + OFFSET_BETWEEN_SLOTS);
    const int32_t which_y = static_cast<int32_t>(input.mouse.y) / (static_cast<int32_t>(PIXELS_PER_TILE) + OFFSET_BETWEEN_SLOTS);
    if(which_x >= 0 && which_x < PLAYER_INVENTORY_X && which_x >= 0 && which_y < inv_rows_to_display){
        clicked_inv = true;
        slot_rect.x = which_x * (PIXELS_PER_TILE + OFFSET_BETWEEN_SLOTS);
        slot_rect.y = which_y * (PIXELS_PER_TILE + OFFSET_BETWEEN_SLOTS);
        auto& slot = game.inv.items[which_y * PLAYER_INVENTORY_X + which_x];

        if(CheckCollisionPointRec(input.mouse, slot_rect)){
            game.hovering = true;
            game.hovered_index = which_y * PLAYER_INVENTORY_X + which_x;
            if(input.left_click){
                if(!game.inv_on){
                    game.selected = which_x;
                }
                else{
                    if(slot.item_id == game.mouse.item_id && !slot.empty()){
                        slot.merge(game.mouse);
                    }
                    else{
                        std::swap(game.mouse, slot);
                    }
                }
            }
            else if(input.right_click && game.inv_on){
                if(game.mouse.item_id == ItemId::Air && game.mouse.can_merge(slot)){
                    const int32_t half = slot.count / 2;
                    game.mouse.merge_some(slot, half);
                }
                else if(slot.can_merge(game.mouse) && slot.free() >= 1){
                    slot.merge_some(game.mouse, 1);
                }
            }
        }
    }

    if(!clicked_inv && game.inv_on && game.mouse.item_id != ItemId::Air){
        Vector2 drop_pos = world.player.pos;
        drop_pos.y += PLAYER_HITBOX.y + PLAYER_HITBOX.height / 2;
        drop_pos.x += world.player.facing_left? -1 : 1;

        if(world.contains(floorf(drop_pos.x), floorf(drop_pos.y))){
            std::uniform_real_distribution<> dist(.25f, .75f);
            Vector2 pos_within{drop_pos.x - floorf(drop_pos.x), static_cast<float>(dist(global.rng))};
            bool space = world.space_at(drop_pos.x, drop_pos.y, game.mouse.item_id) >= 1;

            if(space){
                if(input.right_click){
                    world.drop_some_at(
                        drop_pos.x,
                        drop_pos.y,
                        game.mouse,
                        pos_within,
                        1
                    );
                }
                else if(input.left_click){
                    world.drop_at(
                        drop_pos.x,
                        drop_pos.y,
                        game.mouse,
                        pos_within
                    );
                }
            }
        }
    }

    Vector2 cursor_tile_pos = GetScreenToWorld2D(input.mouse, game.cam) / PIXELS_PER_TILE;
    if(input.break_held && !clicked_inv && !game.inv_on && within_range(cursor_tile_pos)){
        world.break_at(cursor_tile_pos.x, cursor_tile_pos.y);
    }
    else if(input.place_held && !clicked_inv && !game.inv_on && within_range(cursor_tile_pos)){
        ItemStack& selected_item = game.inv.items[game.selected];
        if(world.contains(cursor_tile_pos.x, cursor_tile_pos.y)
            && world.can_place_at(cursor_tile_pos.x, cursor_tile_pos.y, selected_item.item_id)){

            world.place_at(cursor_tile_pos.x, cursor_tile_pos.y, selected_item);
        }
    }

    bool could_be_platforms_under_player = !world.player.ground_buffer.done() && world.player.pos.y + SKIN_WIDTH < WORLD_HEIGHT;
    bool platforms_under_player{};
    if (could_be_platforms_under_player){
        const float y_position = world.player.pos.y + PLAYER_HITBOX.y + PLAYER_HITBOX.height + SKIN_WIDTH;
        auto& tile1 = global.tiles[world.map[y_position][world.player.pos.x + PLAYER_HITBOX.x]];
        auto& tile2 = global.tiles[world.map[y_position][world.player.pos.x + PLAYER_HITBOX.x + PLAYER_HITBOX.width]];
        
        platforms_under_player = (tile1.colision == TileColision::Air || tile1.colision == TileColision::Platform)
            && (tile2.colision == TileColision::Air || tile2.colision == TileColision::Platform);
    }
    bool player_going_down_platform = platforms_under_player && input.dir.y >= Y_THRESHHOLD_TO_GO_DOWN_A_PLATFORM;

    const bool submerged = global.tiles[world.map[world.player.pos.y][world.player.pos.x]].type == TileType::Liquid;
    const float speed_modifier = submerged? SUBMERGED_SPEED_MULTIPLIER : 1.f;

    if(input.dir.x < 0){
        world.player.vel.x -= PLAYER_ACCELERATION * DT;
        world.player.vel.x = std::max(world.player.vel.x, -PLAYER_SPEED);
    }
    else if(input.dir.x > 0){
        world.player.vel.x += PLAYER_ACCELERATION * DT;
        world.player.vel.x = std::min(world.player.vel.x, PLAYER_SPEED);
    }
    else if(world.player.vel.x < 0){
        world.player.vel.x += PLAYER_DECELERATION * DT;
        world.player.vel.x = std::min(world.player.vel.x, 0.f);
    }
    else if (world.player.vel.x > 0){
        world.player.vel.x -= PLAYER_DECELERATION  * DT;
        world.player.vel.x = std::max(world.player.vel.x, 0.f);
    }
    
    world.player.vel.y += GRAVITY_ACCELERATION * DT;
    if (!world.player.jump_buffer.done() && (submerged || !world.player.ground_buffer.done()) && !player_going_down_platform && !world.player.jumped){
        world.player.jumped = true;
        world.player.vel.y = -JUMP_ACCELERATION;
    }
    else if (world.player.vel.y > 0){
        world.player.vel.y += GRAVITY_ACCELERATION * speed_modifier * DT;
        world.player.vel.y = std::min(world.player.vel.y, GRAVITY_SPEED * speed_modifier);
    }
    else if(!input.jump_held){
        world.player.vel.y = 0;
    }

    if(!world.player.jump_buffer.done() && player_going_down_platform){
        world.player.jumped = true;
    }

    if(world.player.vel.x != 0){
        world.player.facing_left = world.player.vel.x < 0;
    }

    world.player.respawning= false;
    world.collisions();

    if (global.tiles[world.map[world.player.pos.y][world.player.pos.x]].type == TileType::Checkpoint){
        world.player.spawn_x = world.player.pos.x;
        world.player.spawn_y = world.player.pos.y;
    }

    auto rect_info = RectCoords::make(move_rect_by_vector(PLAYER_HITBOX, world.player.pos));
    for(int32_t y = rect_info.min_y; y <= rect_info.max_y; y++){
        for(int32_t x = rect_info.min_x; x <= rect_info.max_x; x++){
            if(!world.contains(x, y)){
                continue;
            }
            auto& stacks = world.dropped[world.player.pos.y][world.player.pos.x];
            for(auto stack_it = stacks.begin(); stack_it != stacks.end();){
                if(CheckCollisionRecs(
                    move_rect_by_vector(PLAYER_HITBOX, world.player.pos),
                    move_rect_by_vector(DROPPED_STACK_HITBOX, stack_it->pos_within + vector2_floor(world.player.pos)))){
                    game.inv.add(*stack_it);
                    
                    if(stack_it->empty()){
                        stack_it = stacks.remove(stack_it);
                        continue;
                    }
                }
                stack_it += 1;
            }
        }
    }

    Vector2 screen_dimensions{static_cast<float>(GetRenderWidth()), static_cast<float>(GetRenderHeight())};
    game.cam.zoom = std::clamp(expf(logf(game.cam.zoom) + input.scroll), ZOOM_MIN, ZOOM_MAX);
    game.cam.offset = screen_dimensions / 2.f;
    game.cam.target = world.player.pos * PIXELS_PER_TILE;
    game.cam.target.y -= PIXELS_PER_TILE * .5f;
    Vector2 minimum_offset = screen_dimensions / 2.f / game.cam.zoom;
    game.cam.target.x = std::clamp(game.cam.target.x, minimum_offset.x, WORLD_WIDTH * PIXELS_PER_TILE - minimum_offset.x);
    game.cam.target.y = std::clamp(game.cam.target.y, minimum_offset.y, WORLD_HEIGHT * PIXELS_PER_TILE - minimum_offset.y);
}

void game_draw(){
    const auto& world = game.world;

    DrawTexturePro(
        global.assets.background,
        {
            0,
            0,
            static_cast<float>(global.assets.background.width),
            static_cast<float>(global.assets.background.height)
        },
        {
            0,
            0,
            static_cast<float>(GetRenderWidth()),
            static_cast<float>(GetRenderHeight())
        },
        {},
        {},
        WHITE
    );
    
    BeginMode2D(game.cam);

    for(int32_t y{}; y < WORLD_HEIGHT; y++){
        for(int32_t x{}; x < WORLD_WIDTH; x++){
            TileId tile_id = world.map[y][x];
            TileSprite& sprite = global.assets.tile_sprites[tile_id];

            auto draw = [&](Rectangle src, Color tint = WHITE){
                DrawTexturePro(
                    sprite.tex,
                    src,
                    {x * PIXELS_PER_TILE, y * PIXELS_PER_TILE, PIXELS_PER_TILE, PIXELS_PER_TILE},
                    {},
                    {},
                    tint
                );
            };

            switch(sprite.type){
                case TileSpriteType::Normal:
                    draw(sprite.rects.normal);
                    break;
                case TileSpriteType::SpecialTop:{
                    int32_t test_y = y - 1;
                    if(test_y < 0 || world.map[test_y][x] != tile_id){
                        draw(sprite.rects.special_top.top);
                        break;
                    }
                    draw(sprite.rects.special_top.normal);
                    break;
                }
                case TileSpriteType::Tree:{
                    float grow_fraction = world.trees[y][x].timer.progress();
                    Color tree_color = sprite.rects.tree.tint;

                    if(grow_fraction < GROW_0){
                        draw(sprite.rects.tree.grow_0, tree_color);
                    }
                    else if(grow_fraction < GROW_1){
                        draw(sprite.rects.tree.grow_1, tree_color);
                    }
                    else if(grow_fraction < GROW_2){
                        draw(sprite.rects.tree.grow_2, tree_color);
                    }
                    else if(grow_fraction < GROW_3){
                        draw(sprite.rects.tree.grow_3, tree_color);
                    }
                    else if(grow_fraction < GROW_4){
                        draw(sprite.rects.tree.grow_4, tree_color);
                    }
                    else if(grow_fraction < GROW_5_END){
                        draw(sprite.rects.tree.grow_5, tree_color);
                    }
                    else{
                        draw(sprite.rects.tree.grow_5, tree_color);
                        Sprite item_sprite = global.assets.item_sprites[sprite.rects.tree.grown_item];
                        DrawTexturePro(
                            global.assets.grown_outline.tex,
                            global.assets.grown_outline.rect,
                            {x * PIXELS_PER_TILE, y * PIXELS_PER_TILE, PIXELS_PER_TILE, PIXELS_PER_TILE},
                            {},
                            {},
                            {255, 255, 255, 50}
                        );
                        DrawTexturePro(
                            item_sprite.tex,
                            item_sprite.rect,
                            {(x + .25f) * PIXELS_PER_TILE, (y + .25f) * PIXELS_PER_TILE, PIXELS_PER_MINI_ICON, PIXELS_PER_MINI_ICON}, 
                            {},
                            {},
                            WHITE
                        );
                    }
                    break;
                }
                case TileSpriteType::Attached:{
                    auto is_attachable = [&](int32_t test_x, int32_t test_y){
                        if (test_x < 0 || test_y < 0 || test_x >= WORLD_WIDTH || test_y >= WORLD_HEIGHT){
                            return true;
                        }

                        const TileId checked_id = world.map[test_y][test_x];
                        const Tile& tile = global.tiles[checked_id];
                        return (tile.colision == TileColision::Solid || (tile.colision == TileColision::Platform && test_y == y + 1)) && checked_id != tile_id;
                    };

                    if(is_attachable(x, y + 1)){
                        draw(sprite.rects.attached.up);
                    }
                    else if(is_attachable(x, y - 1)){
                        draw(sprite.rects.attached.down);
                    }
                    else if(is_attachable(x - 1, y)){
                        draw(sprite.rects.attached.right);
                    }
                    else if(is_attachable(x + 1, y)){
                        draw(sprite.rects.attached.left);
                    }
                    else{
                        draw(sprite.rects.attached.normal);
                    }
                    break;
                }
                case TileSpriteType::Checkpoint:
                    if(world.player.spawn_x == x && world.player.spawn_y == y){
                        draw(sprite.rects.checkpoint.active);
                    }
                    else{
                        draw(sprite.rects.checkpoint.normal);
                    }
                    break;
            }

            if(within_range(x, y) && world.can_place_at(x, y, game.inv[game.selected].item_id)){
                DrawTexturePro(
                    global.assets.place_indicator.tex,
                    global.assets.place_indicator.rect,
                    {x * PIXELS_PER_TILE, y * PIXELS_PER_TILE, PIXELS_PER_TILE, PIXELS_PER_TILE},
                    {},
                    {},
                    {255, 255, 255, 50}
                );
            }
        }
    }

    Rectangle player_rect = global.assets.player.rect;
    if (world.player.facing_left){
        player_rect.width *= -1;
    }

    DrawTexturePro(
        global.assets.player.tex,
        player_rect,
        {world.player.pos.x * PIXELS_PER_TILE, world.player.pos.y * PIXELS_PER_TILE, PIXELS_PER_TILE, PIXELS_PER_TILE},
        PLAYER_DRAWING_ORIGIN,
        {},
        WHITE
    );

    for(int32_t y{}; y < WORLD_HEIGHT; y++){
        for(int32_t x{}; x < WORLD_WIDTH; x++){
            for(auto& dropped : world.dropped[y][x]){
                if(dropped.empty()){
                    continue;
                }

                Sprite sprite = global.assets.item_sprites[dropped.item_id];
                Rectangle dropped_rect{
                    .x = (x + dropped.pos_within.x) * PIXELS_PER_TILE,
                    .y = (y + dropped.pos_within.y) * PIXELS_PER_TILE,
                    .width = PIXELS_PER_MINI_ICON,
                    .height = PIXELS_PER_MINI_ICON,
                };
                Rectangle outline_rect{
                    .x = (x + dropped.pos_within.x) * PIXELS_PER_TILE,
                    .y = (y + dropped.pos_within.y) * PIXELS_PER_TILE,
                    .width = PIXELS_PER_TILE,
                    .height = PIXELS_PER_TILE,
                };
                dropped_rect.y += sin(global.elapsed * 4) * 2;
                outline_rect.y += sin(global.elapsed * 4) * 2;
                DrawTexturePro(sprite.tex, sprite.rect, dropped_rect, DROPPED_STACK_DRAWING_ORIGIN, {}, WHITE);
                DrawTexturePro(global.assets.dropped_outline.tex, global.assets.dropped_outline.rect, outline_rect, Vector2{PIXELS_PER_TILE, PIXELS_PER_TILE} / 2.f, {}, WHITE);
                if(dropped.count > 1){
                    DrawText(std::to_string(dropped.count).c_str(), dropped_rect.x, dropped_rect.y, 8, BLACK);
                }
            }
        }
    }

    // Rectangle player_hurtbox = game.player.hurtbox;
    // player_hurtbox.x += game.player.pos.x;
    // player_hurtbox.y += game.player.pos.y;
    // player_hurtbox.x *= g.TILE_PIXELS;
    // player_hurtbox.y *= g.TILE_PIXELS;
    // player_hurtbox.width *= g.TILE_PIXELS;
    // player_hurtbox.height *= g.TILE_PIXELS;
    // DrawRectanglePro(player_hurtbox, {}, {}, {255, 0, 0, 100});

    EndMode2D();
    
    Rectangle slot_dest{.width = PIXELS_PER_TILE, .height = PIXELS_PER_TILE};
    for(size_t y{}; y < PLAYER_INVENTORY_Y; y++){
        for(size_t x{}; x < PLAYER_INVENTORY_X; x++){
            auto& item = game.inv[y * PLAYER_INVENTORY_X + x];
            DrawRectangleRec(slot_dest, {0, 0, 0, 100});
            Sprite sprite = global.assets.item_sprites[item.item_id];
            
            DrawTexturePro(sprite.tex, sprite.rect, slot_dest, {}, {}, WHITE);
            if(game.selected == x && y == 0){
                DrawRectangleLinesEx(slot_dest, 1, WHITE);
            }
            if(item.item_id != ItemId::Air){
                DrawText(std::to_string(item.count).c_str(), slot_dest.x, slot_dest.y, 8, BLACK);
            }
            slot_dest.x += PIXELS_PER_TILE + OFFSET_BETWEEN_SLOTS;
        }
        if (!game.inv_on){
            break;
        }
        slot_dest.x = 0;
        slot_dest.y += PIXELS_PER_TILE + OFFSET_BETWEEN_SLOTS;
    }

    Rectangle mouse_rect{global.input.mouse.x, global.input.mouse.y, PIXELS_PER_TILE, PIXELS_PER_TILE};
    Sprite mouse_sprite = global.assets.item_sprites[game.mouse.item_id];
            
    DrawTexturePro(mouse_sprite.tex, mouse_sprite.rect, mouse_rect, {}, {}, WHITE);
    if(game.mouse.item_id != ItemId::Air){
        DrawText(std::to_string(game.mouse.count).c_str(), mouse_rect.x, mouse_rect.y, 8, BLACK);
    }

    if(game.hovering){
        DrawText(global.item_names[game.inv[game.hovered_index].item_id], mouse_rect.x, mouse_rect.y - 8, 8, WHITE);
    }
}