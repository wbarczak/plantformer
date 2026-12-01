#include "Input.hpp"

#include <cmath>

#include "Constants.hpp"

void Input::read(this Input& input, Rectangle window_destination){
    Vector2 mouse = GetMousePosition();
    mouse.x -= window_destination.x;
    mouse.y -= window_destination.y;
    mouse.x /= window_destination.width / WINDOW_WIDTH;
    mouse.y /= window_destination.height / WINDOW_HEIGHT;
    input.mouse.x = floorf(mouse.x);
    input.mouse.y = floorf(mouse.y);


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