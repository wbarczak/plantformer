#pragma once

#include <raylib.h>

struct Input{
    Vector2 mouse{};
    Vector2 dir{};
    bool right_click{};
    bool left_click{};
    bool place_held{};
    bool break_held{};
    bool toggle_inventory{};
    bool jump_pressed{};
    bool jump_held{};

    void read(this Input& input, Rectangle window_destination);
    void consume_presses(this Input& input);
};