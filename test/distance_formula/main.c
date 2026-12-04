#include <stdio.h>

#define UCAVX_COMPILE
#include "ucavx.h"
#include <math.h>

#define DISTANCE_FORMULA_AVX_IMPL(maybe_num_avx_bits, num_avx_bits, type, maybe_type_short, type_short) \
    const size_t types_per_vector_register = (num_avx_bits/8)/sizeof(type); \
    const size_t vector_operations = len / types_per_vector_register; \
    /* fill x, y, z duplicated into each packed section of vector register */ \
    __m##num_avx_bits##maybe_type_short dupx; \
    __m##num_avx_bits##maybe_type_short dupy; \
    __m##num_avx_bits##maybe_type_short dupz; \
    for (size_t j = 0; j < types_per_vector_register; j++) { \
        dupx[j] = x; \
        dupy[j] = y; \
        dupz[j] = z; \
    } \
    for (size_t i = 0; i < vector_operations; i++) { \
        /* declare vector registers and fill with chunk */ \
        __m##num_avx_bits##maybe_type_short vr_arrayx_i; \
        __m##num_avx_bits##maybe_type_short vr_arrayy_i; \
        __m##num_avx_bits##maybe_type_short vr_arrayz_i; \
        for (size_t j = 0; j < types_per_vector_register; j++) { \
            vr_arrayx_i[j] = arrayx[i * types_per_vector_register + j]; \
            vr_arrayy_i[j] = arrayy[i * types_per_vector_register + j]; \
            vr_arrayz_i[j] = arrayz[i * types_per_vector_register + j]; \
        } \
        /* run operations */ \
        __m##num_avx_bits##maybe_type_short vr_xdiff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_arrayx_i, dupx); \
        __m##num_avx_bits##maybe_type_short vr_ydiff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_arrayy_i, dupy); \
        __m##num_avx_bits##maybe_type_short vr_zdiff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_arrayz_i, dupz); \
        __m##num_avx_bits##maybe_type_short vr_xdiffsquare = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_xdiff, vr_xdiff); \
        __m##num_avx_bits##maybe_type_short vr_ydiffsquare = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_ydiff, vr_ydiff); \
        __m##num_avx_bits##maybe_type_short vr_zdiffsquare = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_zdiff, vr_zdiff); \
        __m##num_avx_bits##maybe_type_short vr_diffsquaresum = _mm##maybe_num_avx_bits##_add_p##type_short(_mm##maybe_num_avx_bits##_add_p##type_short(vr_xdiffsquare, vr_ydiffsquare), vr_zdiffsquare); \
        __m##num_avx_bits##maybe_type_short vr_dst_i = _mm##maybe_num_avx_bits##_sqrt_p##type_short(vr_diffsquaresum); \
        /* apply vr_dst_i to dst */ \
        for (size_t j = 0; j < types_per_vector_register; j++) { \
            dst[i * types_per_vector_register + j] = vr_dst_i[j]; \
        } \
    } \
    /* arblen leftovers */ \
    const size_t leftover = len % types_per_vector_register; \
    const size_t leftover_section_start = len - leftover; \
    for (size_t i = leftover_section_start; i < len; i++) { \
        type xdiff = arrayx[i] - x; \
        type ydiff = arrayy[i] - y; \
        type zdiff = arrayz[i] - z; \
        dst[i] = sqrt((xdiff * xdiff) + (ydiff * ydiff) + (zdiff * zdiff)); \
    } do {} while(0)

void distance_formula_scalard(size_t len, double* dst, double* arrayx, double* arrayy, double* arrayz, double x, double y, double z)
{
    for (size_t i = 0; i < len; i++)
    {
        double xdiff = arrayx[i] - x;
        double ydiff = arrayy[i] - y;
        double zdiff = arrayz[i] - z;
        dst[i] = sqrt((xdiff * xdiff) + (ydiff * ydiff) + (zdiff * zdiff));
    }
}

__attribute__((target("avx")))
void distance_formula_avx128d(size_t len, double* dst, double* arrayx, double* arrayy, double* arrayz, double x, double y, double z) {
    DISTANCE_FORMULA_AVX_IMPL(, 128, double, d, d);
}

__attribute__((target("avx2")))
void distance_formula_avx256d(size_t len, double* dst, double* arrayx, double* arrayy, double* arrayz, double x, double y, double z) {
    DISTANCE_FORMULA_AVX_IMPL(256, 256, double, d, d);
}

__attribute__((target("avx512f")))
void distance_formula_avx512d(size_t len, double* dst, double* arrayx, double* arrayy, double* arrayz, double x, double y, double z) {
    DISTANCE_FORMULA_AVX_IMPL(512, 512, double, d, d);
}

void distance_formula_scalarf(size_t len, float* dst, float* arrayx, float* arrayy, float* arrayz, float x, float y, float z)
{
    for (size_t i = 0; i < len; i++)
    {
        float xdiff = arrayx[i] - x;
        float ydiff = arrayy[i] - y;
        float zdiff = arrayz[i] - z;
        dst[i] = sqrt((xdiff * xdiff) + (ydiff * ydiff) + (zdiff * zdiff));
    }
}

__attribute__((target("avx")))
void distance_formula_avx128f(size_t len, float* dst, float* arrayx, float* arrayy, float* arrayz, float x, float y, float z) {
    DISTANCE_FORMULA_AVX_IMPL(, 128, float, , s);
}

__attribute__((target("avx2")))
void distance_formula_avx256f(size_t len, float* dst, float* arrayx, float* arrayy, float* arrayz, float x, float y, float z) {
    DISTANCE_FORMULA_AVX_IMPL(256, 256, float, , s);
}

__attribute__((target("avx512f")))
void distance_formula_avx512f(size_t len, float* dst, float* arrayx, float* arrayy, float* arrayz, float x, float y, float z) {
    DISTANCE_FORMULA_AVX_IMPL(512, 512, float, , s);
}

void arrayd_print(size_t len, const double* in) {
    printf("{");
    for (size_t i = 0; i < len; i++) {
        if (i > 0) { printf(", "); }
        printf("%.1f", in[i]);
    }
    printf("}\n");
}

int arrayd_eq(size_t len, const double* v1, const double* v2)
{
    for (size_t i = 0; i < len; i++)
    {
        if (v1[i] != v2[i])
        {
            return 0;
        }
    }
    return 1;
}

// ucavx design:

// fnptr fns[4] set by implementing program
// fns[0] = scalar
// fns[1] = avx128
// fns[2] = avx256
// fns[3] = avx512

// // returns fnptr of the function that should be used (determined bitwise equivalent to fns[0], the scalar implementation)
// fnptr ucavx_test_for_optimal_impl_d(fns, iters, len, num_array_params, num_scalar_params, generator_fn, void* generator_fn_data, call_dispatch_fn)

// users can implement generator_fn, call_dispatch_fn, call ucavx_test_for_optimal_impl_d, and set the return value to some global variable for the function pointer to the ideal implementation of their avx accelerated functions (or scalar function if bad)

int main() {
    for (size_t i = 1; i < 100; i++) {
        double x = (double)i;
        double y = 2.0 * (double)i;
        double z = 3.0 * (double)i;
        double* dst1 = malloc(i * sizeof(double));
        double* arrayx1 = malloc(i * sizeof(double));
        double* arrayy1 = malloc(i * sizeof(double));
        double* arrayz1 = malloc(i * sizeof(double));
        double* dst2 = malloc(i * sizeof(double));
        double* arrayx2 = malloc(i * sizeof(double));
        double* arrayy2 = malloc(i * sizeof(double));
        double* arrayz2 = malloc(i * sizeof(double));
        for (size_t j = 0; j < i; j++) {
            arrayx1[j] = 1.0 + (double)j;
            arrayy1[j] = 2.0 * (double)j;
            arrayz1[j] = (1.0 + (double)j) * (double)j;
            arrayx2[j] = arrayx1[j];
            arrayy2[j] = arrayy1[j];
            arrayz2[j] = arrayz1[j];
        }
        distance_formula_scalard(i, dst1, arrayx1, arrayy1, arrayz1, x, y, z);
        distance_formula_avx256d(i, dst2, arrayx2, arrayy2, arrayz2, x, y, z);
        if (!arrayd_eq(i, dst1, dst2))
        {
            printf("UNEXPECTEDLY NOT EQUAL\n");
            return 1;
        }
    }
    return 0;
}
