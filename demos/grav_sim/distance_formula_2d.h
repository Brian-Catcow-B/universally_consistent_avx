#ifndef DISTANCE_FORMULA_2D_H
#define DISTANCE_FORMULA_2D_H

#include <stddef.h>

double distance_formula_2d_individual_d(double x1, double y1, double x2, double y2);

void distance_formula_2d_scalar_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y);

__attribute__((target("avx")))
void distance_formula_2d_avx128_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y);

__attribute__((target("avx2")))
void distance_formula_2d_avx256_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y);

__attribute__((target("avx512f")))
void distance_formula_2d_avx512_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y);

#endif // DISTANCE_FORMULA_2D_H
