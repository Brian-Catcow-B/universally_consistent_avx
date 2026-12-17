#ifndef GRAVITY_FORMULA_2D_H
#define GRAVITY_FORMULA_2D_H

#include <stddef.h>

#define GRAVITY_FORMULA_G_CONSTANT 0.6

// each fn here sets index 0 of dst to f_x, the sum of forces in the x direction, and sets index 1 of dst to f_y, the sum of forces in the y direction, each applied to the entry at this_idx.

void gravity_formula_2d_individual_d(double* f_x, double* f_y, double this_x, double this_y, double this_m, double other_x, double other_y, double other_m);

void gravity_formula_2d_scalar_d(size_t len, size_t this_idx, double* dst, const double* array_x, const double* array_y, const double* array_mass);

/*
__attribute__((target("avx")))
void gravity_formula_2d_avx128_d(size_t len, size_t this_idx, double* dst, const double* array_x, const double* array_y, const double* array_mass);

__attribute__((target("avx2")))
void gravity_formula_2d_avx256_d(size_t len, size_t this_idx, double* dst, const double* array_x, const double* array_y, const double* array_mass);

__attribute__((target("avx512f")))
void gravity_formula_2d_avx512_d(size_t len, size_t this_idx, double* dst, const double* array_x, const double* array_y, const double* array_mass);
*/

#endif // GRAVITY_FORMULA_2D_H
