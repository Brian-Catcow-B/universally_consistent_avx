// Universally Consistent AVX (UCAVX). NO WARRANTY. MIT-0 license. Copyright 2026 Brian Billman.
// Original repository at: github.com/brian-catcow-b/universally_consistent_avx

#include <stdio.h>

#define UCAVX_COMPILE
#include "ucavx.h"
#include <math.h>
#include <string.h>
#include <assert.h>

// expects the following to be in scope: size_t len, double* dst, const double* array_x, const double* array_y, const double* array_z, double x, double y, double z
#define DISTANCE_FORMULA_3D_AVX_IMPL(maybe_num_avx_bits, num_avx_bits, type, maybe_type_short, type_short) \
    const size_t types_per_vector_register = (num_avx_bits/8)/sizeof(type); \
    const size_t vector_operations = len / types_per_vector_register; \
    /* fill x, y, z duplicated into each packed section of vector register */ \
    __m##num_avx_bits##maybe_type_short dup_x; \
    __m##num_avx_bits##maybe_type_short dup_y; \
    __m##num_avx_bits##maybe_type_short dup_z; \
    for (size_t j = 0; j < types_per_vector_register; j++) { \
        dup_x[j] = x; \
        dup_y[j] = y; \
        dup_z[j] = z; \
    } \
    for (size_t i = 0; i < vector_operations; i++) { \
        /* declare vector registers and fill with chunk */ \
        __m##num_avx_bits##maybe_type_short vr_array_x_i; \
        __m##num_avx_bits##maybe_type_short vr_array_y_i; \
        __m##num_avx_bits##maybe_type_short vr_array_z_i; \
        for (size_t j = 0; j < types_per_vector_register; j++) { \
            vr_array_x_i[j] = array_x[i * types_per_vector_register + j]; \
            vr_array_y_i[j] = array_y[i * types_per_vector_register + j]; \
            vr_array_z_i[j] = array_z[i * types_per_vector_register + j]; \
        } \
        /* run operations */ \
        __m##num_avx_bits##maybe_type_short vr_x_diff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_array_x_i, dup_x); \
        __m##num_avx_bits##maybe_type_short vr_y_diff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_array_y_i, dup_y); \
        __m##num_avx_bits##maybe_type_short vr_z_diff = _mm##maybe_num_avx_bits##_sub_p##type_short(vr_array_z_i, dup_z); \
        __m##num_avx_bits##maybe_type_short vr_x_diff_square = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_x_diff, vr_x_diff); \
        __m##num_avx_bits##maybe_type_short vr_y_diff_square = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_y_diff, vr_y_diff); \
        __m##num_avx_bits##maybe_type_short vr_z_diff_square = _mm##maybe_num_avx_bits##_mul_p##type_short(vr_z_diff, vr_z_diff); \
        __m##num_avx_bits##maybe_type_short vr_diff_square_sum = _mm##maybe_num_avx_bits##_add_p##type_short(_mm##maybe_num_avx_bits##_add_p##type_short(vr_x_diff_square, vr_y_diff_square), vr_z_diff_square); \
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
        type z_diff = array_z[i] - z; \
        dst[i] = sqrt((x_diff * x_diff) + (y_diff * y_diff) + (z_diff * z_diff)); \
    } do {} while(0)

void distance_formula_3d_scalar_d(size_t len, double* dst, const double* array_x, const double* array_y, const double* array_z, double x, double y, double z)
{
    for (size_t i = 0; i < len; i++)
    {
        double x_diff = array_x[i] - x;
        double y_diff = array_y[i] - y;
        double z_diff = array_z[i] - z;
        dst[i] = sqrt((x_diff * x_diff) + (y_diff * y_diff) + (z_diff * z_diff));
    }
}

__attribute__((target("avx")))
void distance_formula_3d_avx128_d(size_t len, double* dst, const double* array_x, const double* array_y, const double* array_z, double x, double y, double z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(, 128, double, d, d);
}

__attribute__((target("avx2")))
void distance_formula_3d_avx256_d(size_t len, double* dst, const double* array_x, const double* array_y, const double* array_z, double x, double y, double z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(256, 256, double, d, d);
}

__attribute__((target("avx512f")))
void distance_formula_3d_avx512_d(size_t len, double* dst, const double* array_x, const double* array_y, const double* array_z, double x, double y, double z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(512, 512, double, d, d);
}

void distance_formula_3d_scalarf(size_t len, float* dst, const float* array_x, const float* array_y, const float* array_z, float x, float y, float z)
{
    for (size_t i = 0; i < len; i++)
    {
        float x_diff = array_x[i] - x;
        float y_diff = array_y[i] - y;
        float z_diff = array_z[i] - z;
        dst[i] = sqrt((x_diff * x_diff) + (y_diff * y_diff) + (z_diff * z_diff));
    }
}

__attribute__((target("avx")))
void distance_formula_3d_avx128f(size_t len, float* dst, const float* array_x, const float* array_y, const float* array_z, float x, float y, float z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(, 128, float, , s);
}

__attribute__((target("avx2")))
void distance_formula_3d_avx256f(size_t len, float* dst, const float* array_x, const float* array_y, const float* array_z, float x, float y, float z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(256, 256, float, , s);
}

__attribute__((target("avx512f")))
void distance_formula_3d_avx512f(size_t len, float* dst, const float* array_x, const float* array_y, const float* array_z, float x, float y, float z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(512, 512, float, , s);
}

typedef void (*Distance_Formula_3d_Fn)(size_t, double*, const double*, const double*, const double*, double, double, double);

void dispatch_fn_d(void* sv_fn, size_t len_array, double* dst_array_d, size_t argc_array_d, const double *const * argvarrayd, size_t argc_scalar_d, const double* argvscalar_d)
{
    Distance_Formula_3d_Fn df3dfn = (Distance_Formula_3d_Fn)sv_fn;
    (void)argc_array_d;
    (void)argc_scalar_d;
    assert(argc_array_d == 3);
    assert(argc_scalar_d == 3);
    df3dfn(len_array, dst_array_d, argvarrayd[0], argvarrayd[1], argvarrayd[2], argvscalar_d[0], argvscalar_d[1], argvscalar_d[2]);
}

struct Generator_Data {
    size_t prev_array_idx;
};

#define EOD_ARRAY_IDX 100000
struct UCAVX_Generated_Data_D generator_fn_d(size_t array_idx, size_t param_idx, int is_array_param, void* generator_data)
{
    struct Generator_Data* gd = (struct Generator_Data*)generator_data;
    assert(array_idx == 0 || gd->prev_array_idx + 1 == array_idx);
    gd->prev_array_idx = array_idx;
    struct UCAVX_Generated_Data_D dataout;
    dataout.is_end_of_data = (array_idx >= EOD_ARRAY_IDX);
    if (dataout.is_end_of_data) { return dataout; }
    if (is_array_param)
    {
        dataout.data = ((double)(array_idx + 3 * param_idx));
    }
    else
    {
        dataout.data = 0.0;
    }
    return dataout;
}

int main() {
    static void* fns_d[4] = {(void*)distance_formula_3d_scalar_d, (void*)distance_formula_3d_avx128_d, (void*)distance_formula_3d_avx256_d, (void*)distance_formula_3d_avx512_d};
    struct Generator_Data gd = {0};
    enum UCAVX_Scalar_Vector_Index idx = ucavx_find_optimal_fn_d(fns_d, dispatch_fn_d, 3, 3, generator_fn_d, &gd, NULL);
    if (idx < 0) {
        printf("error: %s\n", ucavx_str_from_find_optimal_error((enum UCAVX_Find_Optimal_Error)idx));
        return 1;
    }
    printf("%s\n", ucavx_str_from_scalar_vector_index(idx));
    return 0;
}
