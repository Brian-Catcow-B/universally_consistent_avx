#include <raylib.h>

#include <stdint.h>
#include <math.h>
#include <string.h>

void draw_planet(double x, double y, double mass) {
    DrawCircle((float)x, (float)y, (float)sqrt(mass), LIGHTGRAY);
}

#define ARRAY_DEF(type, name) \
    typedef struct { \
        type* buf; \
        size_t len; \
        size_t cap; \
    } name
#define ARRAY_DEFAULT_CAP 4096
#define ARRAY_MAX_CAP_JUMP (100 * 1024 * 1024)
#define ARRAY_INIT(array_var) \
    array_var.buf = malloc(sizeof(*array_var.buf) * cap); \
    array_var.len = 0; \
    array_var.cap = ARRAY_DEFAULT_CAP
#define ARRAY_INIT_CAP(array_var, cap) \
    array_var.buf = malloc(sizeof(*array_var.buf) * cap); \
    array_var.len = 0; \
    array_var.cap = cap
#define ARRAY_PUSH_BACK(array_var, obj) \
    if (array_var.len == array_var.cap) { \
        array_var.cap += ((array_var.cap > ARRAY_MAX_CAP_JUMP) ? ARRAY_MAX_CAP_JUMP : array_var.cap); \
        array_var.buf = realloc(array_var.buf, sizeof(*array_var.buf) * array_var.cap); \
    } \
    array_var.buf[array_var.len] = obj; \
    array_var.len++
#define ARRAY_ERASE(array_var, erase_idx) \
    if (erase_idx + 1 < array_var.len) { \
        memmove(array_var.buf + erase_idx, array_var.buf + erase_idx + 1, sizeof(*array_var.buf) * (array_var.len - erase_idx - 1)); \
    } \
    array_var.len--
#define ARRAY_FREE(array_var, erase_idx) \
    free(array_var.buf); \
    array_var.buf = NULL

int main(void) {
    int window_width = 800;
    int window_height = 600;
    double window_width_f = (double)window_width;
    double window_height_f = (double)window_height;

    double border_width = window_width_f / 3;
    double border_height = window_height_f - 100;
    double border_x_pos = (window_width_f - border_width) / 2;
    double border_y_pos = (window_height_f - border_height) / 2;

    const int fps = 60;
    InitWindow(window_width, window_height, "Game");
    SetTargetFPS(fps);

    while(!WindowShouldClose())
    {
        // INPUT
        int userInput = GetKeyPressed();
        while(userInput)
        {
            switch (userInput) {
                case KEY_F3:
                    break;
                default:
                    break;
            }
            userInput = GetKeyPressed();
        }
        BeginDrawing();

        // UPDATE

        // INIT DRAW OBJECTS
        Rectangle border = {(float)border_x_pos, (float)border_y_pos, (float)border_width, (float)border_height};

        // DRAW
        ClearBackground(BLACK);
        //void DrawCircle(int centerX, int centerY, float radius, Color color);
        DrawRectangleLinesEx(border, 3, GREEN);
        draw_planet(400, 300, 10000);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

