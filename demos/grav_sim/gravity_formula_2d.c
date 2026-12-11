#include "gravity_formula_2d.h"

#include <math.h>

void gravity_formula_2d_scalar_d(size_t len, size_t this_idx, double* dst, const double* array_x, const double* array_y, const double* array_mass) {
    // goal: put F_x in dst[0] and F_y in dst[1] where F_x is the
    // sum of all forces in the x direction on this and
    // F_y is the sum of all forces in the y direction on this
    // good luck
    double sum_f_x = 0.0;
    double sum_f_y = 0.0;
    double this_x = array_x[this_idx];
    double this_y = array_y[this_idx];
    double this_m = array_mass[this_idx];
    for (size_t i = 0; i < len; i++) {
        if (i == this_idx) { continue; }
        double x = array_x[i];
        double y = array_y[i];
        double m = array_mass[i];
        double diff_x = this_x - x;
        double diff_y = this_y - y;
        double r = sqrt(diff_x * diff_x + diff_y * diff_y);
        double f_x = (GRAVITY_FORMULA_G_CONSTANT * this_m * m * diff_x) / (r * r * r);
        double f_y = (GRAVITY_FORMULA_G_CONSTANT * this_m * m * diff_y) / (r * r * r);
        sum_f_x += f_x;
        sum_f_y += f_y;
    }
    dst[0] = sum_f_x;
    dst[1] = sum_f_y;
}

/*
__attribute__((target("avx")))
void gravity_formula_2d_avx128_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y) {
}

__attribute__((target("avx2")))
void gravity_formula_2d_avx256_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y) {
}

__attribute__((target("avx512f")))
void gravity_formula_2d_avx512_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y) {
}
*/
