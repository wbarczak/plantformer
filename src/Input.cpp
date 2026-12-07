#include "Input.hpp"

#include <cmath>

#include "Constants.hpp"
#include "raylib.h"

#include "Global.hpp"

void Input::read(this Input& input){
    input.mouse = GetMousePosition();

    input.scroll = GetMouseWheelMove() * SCROLL_SENSIVITY;

    input.right_click = input.right_click || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
    input.left_click = input.left_click || IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    input.toggle_inventory = input.toggle_inventory || IsKeyPressed(KEY_TAB);

    input.dir.x = -IsKeyDown(KEY_A) + IsKeyDown(KEY_D);
    input.dir.y = -IsKeyDown(KEY_W) + IsKeyDown(KEY_S);
    
    input.jump_pressed = input.jump_pressed || IsKeyPressed(KEY_SPACE);
    input.jump_held = IsKeyDown(KEY_SPACE);

    input.place_held = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    input.break_held = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
}

void Input::consume_presses(this Input& input){
    input.right_click = false;
    input.left_click = false;
    input.toggle_inventory = false;
    input.jump_pressed = false;
}