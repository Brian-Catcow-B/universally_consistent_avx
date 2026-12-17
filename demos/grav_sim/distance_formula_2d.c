#include "distance_formula_2d.h"

#include <immintrin.h>
#include <math.h>

double distance_formula_2d_individual_d(double x1, double y1, double x2, double y2) {
    double x_diff = x1 - x2;
    double y_diff = y1 - y2;
    return sqrt(x_diff * x_diff + y_diff * y_diff);
}

// expects the following to be in scope: size_t len, double* dst, const double* array_x, const double* array_y, double x, double y
#define DISTANCE_FORMULA_2D_AVX_IMPL(maybe_num_avx_bits, num_avx_bits, type, maybe_type_short, type_short) \
    const size_t types_per_vector_register = (num_avx_bits/8)/sizeof(type); \
    const size_t vector_operations = len / types_per_vector_register; \
    /* fill x, y, z duplicated into each packed section of vector register */ \
    __m##num_avx_bits##maybe_type_short dup_x; \
    __m##num_avx_bits##maybe_type_short dup_y; \
    for (size_t j = 0; j < types_per_vector_register; j++) { \
        dup_x[j] = x; \
        dup_y[j] = y; \
    } \
    for (size_t i = 0; i < vector_operations; i++) { \
        /* declare vector registers and fill with chunk */ \
        __m##num_avx_bits##maybe_type_short vr_array_x_i; \
        __m##num_avx_bits##maybe_type_short vr_array_y_i; \
        for (size_t j = 0; j < types_per_vector_register; j++) { \
            vr_array_x_i[j] = array_x[i * types_per_vector_register + j]; \
            vr_array_y_i[j] = array_y[i * types_per_vector_register + j]; \
        } \
        /* run operations */ \
        __m##num_avx_bits##maybe_type_short vr_x_diff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_array_x_i, dup_x); \
        __m##num_avx_bits##maybe_type_short vr_y_diff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_array_y_i, dup_y); \
        __m##num_avx_bits##maybe_type_short vr_x_diff_square = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_x_diff, vr_x_diff); \
        __m##num_avx_bits##maybe_type_short vr_y_diff_square = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_y_diff, vr_y_diff); \
        __m##num_avx_bits##maybe_type_short vr_diff_square_sum = _mm##maybe_num_avx_bits##_add_p##type_short(vr_x_diff_square, vr_y_diff_square); \
        __m##num_avx_bits##maybe_type_short vr_dst_i = _mm##maybe_num_avx_bits##_sqrt_p##type_short(vr_diff_square_sum); \
        /* apply vr_dst_i to dst */ \
        for (size_t j = 0; j < types_per_vector_register; j++) { \
            dst[i * types_per_vector_register + j] = vr_dst_i[j]; \
        } \
    } \
    /* arblen leftovers */ \
    const size_t leftover = len % types_per_vector_register; \
    const size_t leftover_section_start = len - leftover; \
    for (size_t i = leftover_section_start; i < len; i++) { \
        type x_diff = array_x[i] - x; \
        type y_diff = array_y[i] - y; \
        dst[i] = sqrt((x_diff * x_diff) + (y_diff * y_diff)); \
    } do {} while(0)

void distance_formula_2d_scalar_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y)
{
    for (size_t i = 0; i < len; i++)
    {
        double x_diff = array_x[i] - x;
        double y_diff = array_y[i] - y;
        dst[i] = sqrt((x_diff * x_diff) + (y_diff * y_diff));
    }
}

__attribute__((target("avx")))
void distance_formula_2d_avx128_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y) {
    DISTANCE_FORMULA_2D_AVX_IMPL(, 128, double, d, d);
}

__attribute__((target("avx2")))
void distance_formula_2d_avx256_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y) {
    DISTANCE_FORMULA_2D_AVX_IMPL(256, 256, double, d, d);
}

__attribute__((target("avx512f")))
void distance_formula_2d_avx512_d(size_t len, double* dst, const double* array_x, const double* array_y, double x, double y) {
    DISTANCE_FORMULA_2D_AVX_IMPL(512, 512, double, d, d);
}

