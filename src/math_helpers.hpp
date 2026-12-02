#pragma once

#include <cmath>

#include <raylib.h>
#include <raymath.h>

struct RectCoords{
    float min_x{}, max_x{}, min_y{}, max_y{};

    RectCoords static constexpr make(Rectangle rect){
        RectCoords coords;
        coords.calcualte(rect);
        return coords;
    }

    void constexpr calcualte(this RectCoords& coords, Rectangle rect){
        coords.min_x = rect.x;
        coords.max_x = rect.x + rect.width;
        coords.min_y = rect.y;
        coords.max_y = rect.y + rect.height;
    }
};

Rectangle inline move_rect_by_vector(Rectangle rect, Vector2 vec){
    rect.x += vec.x;
    rect.y += vec.y;
    return rect;
}

Vector2 inline vector2_floor(Vector2 vec){
    return Vector2{floorf(vec.x), floorf(vec.y)};
}