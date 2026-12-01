#pragma once

#include <cmath>

#include <raylib.h>
#include <raymath.h>

Rectangle inline move_rect_by_vector(Rectangle rect, Vector2 vec){
    rect.x += vec.x;
    rect.y += vec.y;
    return rect;
}

Vector2 inline vector2_floor(Vector2 vec){
    return Vector2{floorf(vec.x), floorf(vec.y)};
}