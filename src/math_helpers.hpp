#pragma once

#include <cmath>

#include <raylib.h>
#include <raymath.h>

struct RectCoords{
    float min_x{}, max_x{}, min_y{}, max_y{};
};

RectCoords inline make_rect_coords(Rectangle rect){
    return RectCoords{
        .min_x = rect.x,
        .max_x = rect.x + rect.width,
        .min_y = rect.y,
        .max_y = rect.y + rect.height,
    };
}

Rectangle inline move_rect_by_vector(Rectangle rect, Vector2 vec){
    rect.x += vec.x;
    rect.y += vec.y;
    return rect;
}

Vector2 inline vector2_floor(Vector2 vec){
    return Vector2{floorf(vec.x), floorf(vec.y)};
}