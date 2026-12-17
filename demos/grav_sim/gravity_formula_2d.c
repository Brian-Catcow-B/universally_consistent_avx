#include "gravity_formula_2d.h"

#include <math.h>

void gravity_formula_2d_individual_d(double* f_x, double* f_y, double this_x, double this_y, double this_m, double other_x, double other_y, double other_m) {
    double diff_x = other_x - this_x;
    double diff_y = other_y - this_y;
    double r = sqrt(diff_x * diff_x + diff_y * diff_y);
    *f_x = (GRAVITY_FORMULA_G_CONSTANT * this_m * other_m * diff_x) / (r * r * r);
    *f_y = (GRAVITY_FORMULA_G_CONSTANT * this_m * other_m * diff_y) / (r * r * r);
}

void gravity_formula_2d_scalar_d(size_t len, size_t this_idx, double* dst, const double* array_x, const double* array_y, const double* array_mass) {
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
