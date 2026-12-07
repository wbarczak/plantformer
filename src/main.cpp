#include <algorithm>
#include <cstdlib>
#include <cmath>

#include <raylib.h>
#include <raymath.h>

#include "Global.hpp"
#include "Constants.hpp"

int main(){
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_NAME);
    SetExitKey(KEY_NULL);

    // char* db = LoadFileText("gamecontrollerdb.txt");
    // if (db) {
    //     SetGamepadMappings(db);
    //     UnloadFileText(db);
    // }

    global.init();
    ScreenId active_screen_id = global.active_screen_id;
    const Screen* active_screen = &global.screens[active_screen_id];
    active_screen->on_enter();

    float timer{};
    while (!WindowShouldClose()){
        global.input.read();

        global.elapsed += GetFrameTime();

        timer += GetFrameTime();
        timer = std::min(timer, .2f);
        while (timer >= DT){
            timer -= DT;
            active_screen->update();
            global.input.consume_presses();
        }

        BeginDrawing();
        ClearBackground(BLACK);

        active_screen->draw();

        EndDrawing();

        if(active_screen_id != global.active_screen_id){
            active_screen->on_exit();
            active_screen = &global.screens[global.active_screen_id];
            active_screen->on_enter();
        }
    }

    active_screen->on_exit();

    CloseWindow();
}