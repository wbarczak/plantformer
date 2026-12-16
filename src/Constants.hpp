#pragma once

#include <cstdint>
#include <cstdlib>

#include "raylib.h"

static constexpr int32_t WINDOW_WIDTH = 640;
static constexpr int32_t WINDOW_HEIGHT = 360;
inline const char* WINDOW_NAME = "Plantformer";

static constexpr float PIXELS_PER_TILE = 32;
static constexpr float PIXELS_PER_MINI_ICON = PIXELS_PER_TILE / 2;

static constexpr int32_t TICKRATE = 60;
static constexpr float DT = 1.f / TICKRATE;

static constexpr int32_t WORLD_WIDTH = 100;
static constexpr int32_t WORLD_HEIGHT = 60;
static constexpr size_t MAX_DROPPED_STACKS_PER_TILE = 10;

static constexpr Rectangle DROPPED_STACK_HITBOX{.x = -.25f, .y = -.25f, .width = .5f, .height = .5f};
static constexpr Rectangle PLAYER_HITBOX{.x = -.25f, .y = -.75f, .width = .5f, .height = .75f};

static constexpr Vector2 DROPPED_STACK_DRAWING_ORIGIN{.5f * PIXELS_PER_MINI_ICON, .5f * PIXELS_PER_MINI_ICON};
static constexpr Vector2 PLAYER_DRAWING_ORIGIN{PIXELS_PER_TILE / 2.f, PIXELS_PER_TILE};

static constexpr float PLAYER_SPEED = 6;
static constexpr float PLAYER_ACCELERATION = 30;
static constexpr float PLAYER_DECELERATION = 50;
static constexpr float GRAVITY_SPEED = 15;
static constexpr float GRAVITY_ACCELERATION = 20;
static constexpr float JUMP_ACCELERATION = 11;
static constexpr float SKIN_WIDTH = 1e-4f;
static constexpr float SUBMERGED_SPEED_MULTIPLIER = .25f;

static constexpr float Y_THRESHHOLD_TO_GO_DOWN_A_PLATFORM = .8;

static constexpr int32_t PLAYER_INVENTORY_X = 10;
static constexpr int32_t PLAYER_INVENTORY_Y = 6;
static constexpr int32_t NORMAL_STACK_SIZE = 1000;
static constexpr int32_t SINGLE_STACK_SIZE = 1;
static constexpr size_t TOOLBAR_INVENTORY_ROW = 0;

static constexpr size_t LOOTTABLE_MAX_POOL_ENTRIES = 10;
static constexpr size_t LOOTTABLE_MAX_POOLS = 10;
static constexpr int32_t LOOTTABLE_MAX_RESULTS = 20;

static constexpr float GROW_STAGE_LENGTH = 1.f / 6.f;
static constexpr float GROW_0 = GROW_STAGE_LENGTH * 1;
static constexpr float GROW_1 = GROW_STAGE_LENGTH * 2;
static constexpr float GROW_2 = GROW_STAGE_LENGTH * 3;
static constexpr float GROW_3 = GROW_STAGE_LENGTH * 4;
static constexpr float GROW_4 = GROW_STAGE_LENGTH * 5;
static constexpr float GROW_5_END = 1.f;

static constexpr float ZOOM_STARTING = 2.f;
static constexpr float ZOOM_MIN = 1.f;
static constexpr float ZOOM_MAX = 10.f;

static constexpr float SCROLL_SENSIVITY = .2f;

static constexpr Vector2 PLAYER_RANGE{2.f, 2.f};