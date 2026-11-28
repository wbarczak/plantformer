#pragma once

#include <raylib.h>

Rectangle inline move_rect_by_vector(Rectangle rect, Vector2 vec){
    rect.x += vec.x;
    rect.y += vec.y;
    return rect;
}