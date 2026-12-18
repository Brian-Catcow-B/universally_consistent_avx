#include <raylib.h>

#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "gravity_formula_2d.h"
#include "distance_formula_2d.h"

typedef struct {
    double x_shift_before;
    double y_shift_before;
    double scale;
    double x_shift_after;
    double y_shift_after;
} planet_draw_hint_t;

void draw_planet(const planet_draw_hint_t* draw_hint, double x, double y, double mass) {
    double draw_x = (x + draw_hint->x_shift_before) * draw_hint->scale + draw_hint->x_shift_after;
    double draw_y = (y + draw_hint->y_shift_before) * draw_hint->scale + draw_hint->y_shift_after;
    double draw_r = sqrt(mass) * draw_hint->scale;
    if (draw_r < 1) { draw_r = 1; }
    DrawCircle(draw_x, draw_y, draw_r, LIGHTGRAY);
}

#define MIN_X_SPAWN (-100.0)
#define MAX_X_SPAWN (100.0)
#define MIN_Y_SPAWN (-100.0)
#define MAX_Y_SPAWN (100.0)

#define ARRAY_DEF(type, name) \
    typedef struct { \
        type* buf; \
        size_t len; \
        size_t cap; \
    } name
#define ARRAY_DEFAULT_CAP 4096
#define ARRAY_MAX_CAP_JUMP (100 * 1024 * 1024)
#define ARRAY_INIT(array_var) \
    array_var.buf = malloc(sizeof(*array_var.buf) * ARRAY_DEFAULT_CAP); \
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
#define ARRAY_FREE(array_var) \
    free(array_var.buf); \
    array_var.buf = NULL

typedef struct {
    double x;
    double y;
    double vel_x;
    double vel_y;
    double mass;
} planet_t;
void planet_combine(planet_t* dst, planet_t* src) {
    double sum_mass = dst->mass + src->mass;
    dst->x = (dst->x * dst->mass + src->x * src->mass) / sum_mass;
    dst->y = (dst->y * dst->mass + src->y * src->mass) / sum_mass;
    dst->vel_x = (dst->vel_x * dst->mass + src->vel_x * src->mass) / sum_mass;
    dst->vel_y = (dst->vel_y * dst->mass + src->vel_y * src->mass) / sum_mass;
    dst->mass = sum_mass;
}
double rand_double(double min, double max) {
    return ((double)rand() / RAND_MAX) * (max - min) + min;
}
void planet_randomize_parts_verbose(double min_x, double max_x, double min_y, double max_y, double min_vel_x, double max_vel_x, double min_vel_y, double max_vel_y, double min_mass, double max_mass, double* x, double* y, double* vel_x, double* vel_y, double* mass) {
    *x = rand_double(min_x, max_x);
    *y = rand_double(min_y, max_y);
    *vel_x = rand_double(min_vel_x, max_vel_x);
    *vel_y = rand_double(min_vel_y, max_vel_y);
    *mass = rand_double(min_mass, max_mass);
}
void planet_randomize_parts(double* x, double* y, double* vel_x, double* vel_y, double* mass) {
    const double MAX_RAND_VEL = 50;
    const double MIN_RAND_MASS = 0.3;
    const double MAX_RAND_MASS = 2;
    planet_randomize_parts_verbose(MIN_X_SPAWN, MAX_X_SPAWN, MIN_Y_SPAWN, MAX_Y_SPAWN, -MAX_RAND_VEL, MAX_RAND_VEL, -MAX_RAND_VEL, MAX_RAND_VEL, MIN_RAND_MASS, MAX_RAND_MASS, x, y, vel_x, vel_y, mass);
}
void planet_randomize(planet_t* self) {
    planet_randomize_parts(&self->x, &self->y, &self->vel_x, &self->vel_y, &self->mass);
}

ARRAY_DEF(planet_t, planet_aos_t);

#define PLANET_DRAW_SQUARE_BEZEL 10
#define PLANET_DRAW_RANGE_EPSILON 40

void init_planet_draw_hint(planet_draw_hint_t* draw_hint, float screen_width, float screen_height) {
    screen_width -= 2 * PLANET_DRAW_SQUARE_BEZEL;
    screen_height -= 2 * PLANET_DRAW_SQUARE_BEZEL;
    const double target_draw_square_size = (screen_width > screen_height) ? screen_height : screen_width;
    const double target_draw_x_ul = (screen_width > screen_height) ? screen_width - screen_height + PLANET_DRAW_SQUARE_BEZEL : PLANET_DRAW_SQUARE_BEZEL;
    const double target_draw_y_ul = PLANET_DRAW_SQUARE_BEZEL;
    double min_x = MIN_X_SPAWN - PLANET_DRAW_RANGE_EPSILON;
    double max_x = MAX_X_SPAWN + PLANET_DRAW_RANGE_EPSILON;
    double min_y = MIN_Y_SPAWN - PLANET_DRAW_RANGE_EPSILON;
    double max_y = MAX_Y_SPAWN + PLANET_DRAW_RANGE_EPSILON;
    double x_range = max_x - min_x;
    double y_range = max_y - min_y;
    double larger_range = (x_range > y_range) ? x_range : y_range;
    draw_hint->x_shift_before = -1.0 * min_x;
    draw_hint->y_shift_before = -1.0 * min_y;
    draw_hint->scale = target_draw_square_size / larger_range;
    if (larger_range < 50) {
        larger_range = 50;
    }
    draw_hint->x_shift_after = target_draw_x_ul - (min_x / larger_range);
    draw_hint->y_shift_after = target_draw_y_ul - (min_y / larger_range);
}
void update_planet_draw_hint(planet_draw_hint_t* draw_hint, const planet_aos_t* planet_array, float screen_width, float screen_height) {
    screen_width -= 2 * PLANET_DRAW_SQUARE_BEZEL;
    screen_height -= 2 * PLANET_DRAW_SQUARE_BEZEL;
    const double target_draw_square_size = (screen_width > screen_height) ? screen_height : screen_width;
    const double target_draw_x_ul = (screen_width > screen_height) ? screen_width - screen_height + PLANET_DRAW_SQUARE_BEZEL : PLANET_DRAW_SQUARE_BEZEL;
    const double target_draw_y_ul = PLANET_DRAW_SQUARE_BEZEL;
    double min_x = 0;
    double max_x = 0;
    double min_y = 0;
    double max_y = 0;
    for (size_t i = 0; i < planet_array->len; i++) {
        double p_x = planet_array->buf[i].x;
        double p_y = planet_array->buf[i].y;
        min_x = (p_x < min_x) ? p_x : min_x;
        max_x = (p_x > max_x) ? p_x : max_x;
        min_y = (p_y < min_y) ? p_y : min_y;
        max_y = (p_y > max_y) ? p_y : max_y;
    }
    min_x -= PLANET_DRAW_RANGE_EPSILON;
    max_x += PLANET_DRAW_RANGE_EPSILON;
    min_y -= PLANET_DRAW_RANGE_EPSILON;
    max_y += PLANET_DRAW_RANGE_EPSILON;
    double x_range = max_x - min_x;
    double y_range = max_y - min_y;
    double larger_range = (x_range > y_range) ? x_range : y_range;
    draw_hint->x_shift_before = -1.0 * min_x;
    draw_hint->y_shift_before = -1.0 * min_y;
    draw_hint->scale = target_draw_square_size / larger_range;
    draw_hint->x_shift_after = target_draw_x_ul - (min_x / larger_range);
    draw_hint->y_shift_after = target_draw_y_ul - (min_y / larger_range);
}

ARRAY_DEF(double, planet_x_soa_t);
ARRAY_DEF(double, planet_y_soa_t);
ARRAY_DEF(double, planet_vel_x_soa_t);
ARRAY_DEF(double, planet_vel_y_soa_t);
ARRAY_DEF(double, planet_mass_soa_t);

#define NUM_PLANETS 300

int main(void) {
    srand(time(NULL));

    // grav_sim vars

    planet_aos_t planet_aos;
    ARRAY_INIT(planet_aos);
    for (size_t i = 0; i < NUM_PLANETS; i++) {
        planet_t random_planet;
        planet_randomize(&random_planet);
        ARRAY_PUSH_BACK(planet_aos, random_planet);
    }
    planet_aos.buf[0].mass += 100;
    planet_aos.buf[0].vel_x /= 10;
    planet_aos.buf[0].vel_y /= 10;
    assert(planet_aos.len == NUM_PLANETS);

    //planet_x_soa_t planet_x_soa;
    //planet_y_soa_t planet_y_soa;
    //planet_vel_x_soa_t planet_vel_x_soa;
    //planet_vel_y_soa_t planet_vel_y_soa;
    //planet_mass_soa_t planet_mass_soa;
    //ARRAY_INIT(planet_x_soa);
    //ARRAY_INIT(planet_y_soa);
    //ARRAY_INIT(planet_vel_x_soa);
    //ARRAY_INIT(planet_vel_y_soa);
    //ARRAY_INIT(planet_mass_soa);

    planet_draw_hint_t planet_draw_hint;

    // raylib vars

    int window_width = 800;
    int window_height = 600;
    double window_width_f = (double)window_width;
    double window_height_f = (double)window_height;

    double border_width = window_width_f / 3;
    double border_height = window_height_f - 100;
    double border_x_pos = (window_width_f - border_width) / 2;
    double border_y_pos = (window_height_f - border_height) / 2;

    const int fps = 60;
    InitWindow(window_width, window_height, "grav_sim");
    SetTargetFPS(fps);
    init_planet_draw_hint(&planet_draw_hint, window_width, window_height);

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

        // combine close planets
        for (size_t i = 0; i < planet_aos.len; i++) {
            for (size_t j = i + 1; j < planet_aos.len; j++) {
                double distance = distance_formula_2d_individual_d(planet_aos.buf[i].x, planet_aos.buf[i].y, planet_aos.buf[j].x, planet_aos.buf[j].y);
                double sqrt_sum_mass = sqrt(planet_aos.buf[i].mass + planet_aos.buf[j].mass);
                // TODO: base this on sum of mass or something
                if (distance / sqrt_sum_mass < 1) {
                    planet_combine(&planet_aos.buf[i], &planet_aos.buf[j]);
                    ARRAY_ERASE(planet_aos, j);
                    j--;
                }
            }
        }
        // determine vel_x and vel_y based on gravity calculations
        for (size_t i = 0; i < planet_aos.len; i++) {
            double sum_f_x = 0;
            double sum_f_y = 0;
            for (size_t j = 0; j < planet_aos.len; j++) {
                if (i == j) { continue; }
                double f_x;
                double f_y;
                gravity_formula_2d_individual_d(&f_x, &f_y, planet_aos.buf[i].x, planet_aos.buf[i].y, planet_aos.buf[i].mass, planet_aos.buf[j].x, planet_aos.buf[j].y, planet_aos.buf[j].mass);
                sum_f_x += f_x;
                sum_f_y += f_y;
            }
            planet_aos.buf[i].vel_x += sum_f_x / planet_aos.buf[i].mass;
            planet_aos.buf[i].vel_y += sum_f_y / planet_aos.buf[i].mass;
        }
        // apply vel_x and vel_y
        for (size_t i = 0; i < planet_aos.len; i++) {
            planet_aos.buf[i].x += planet_aos.buf[i].vel_x / fps;
            planet_aos.buf[i].y += planet_aos.buf[i].vel_y / fps;
        }

        // DRAW

        update_planet_draw_hint(&planet_draw_hint, &planet_aos, window_width, window_height);
        ClearBackground(BLACK);
        for (size_t i = 0; i < planet_aos.len; i++) {
            draw_planet(&planet_draw_hint, planet_aos.buf[i].x, planet_aos.buf[i].y, planet_aos.buf[i].mass);
        }
        EndDrawing();
    }
    ARRAY_FREE(planet_aos);

    //ARRAY_FREE(planet_x_soa);
    //ARRAY_FREE(planet_y_soa);
    //ARRAY_FREE(planet_vel_x_soa);
    //ARRAY_FREE(planet_vel_y_soa);
    //ARRAY_FREE(planet_mass_soa);

    CloseWindow();
    return 0;
}

