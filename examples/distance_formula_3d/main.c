#include <stdio.h>

#define UCAVX_COMPILE
#include "ucavx.h"
#include <math.h>
#include <string.h>
#include <assert.h>

#define DISTANCE_FORMULA_3D_AVX_IMPL(maybe_num_avx_bits, num_avx_bits, type, maybe_type_short, type_short) \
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

void distance_formula_3d_scalard(size_t len, double* dst, const double* arrayx, const double* arrayy, const double* arrayz, double x, double y, double z)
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
void distance_formula_3d_avx128d(size_t len, double* dst, const double* arrayx, const double* arrayy, const double* arrayz, double x, double y, double z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(, 128, double, d, d);
}

__attribute__((target("avx2")))
void distance_formula_3d_avx256d(size_t len, double* dst, const double* arrayx, const double* arrayy, const double* arrayz, double x, double y, double z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(256, 256, double, d, d);
}

__attribute__((target("avx512f")))
void distance_formula_3d_avx512d(size_t len, double* dst, const double* arrayx, const double* arrayy, const double* arrayz, double x, double y, double z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(512, 512, double, d, d);
}

void distance_formula_3d_scalarf(size_t len, float* dst, const float* arrayx, const float* arrayy, const float* arrayz, float x, float y, float z)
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
void distance_formula_3d_avx128f(size_t len, float* dst, const float* arrayx, const float* arrayy, const float* arrayz, float x, float y, float z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(, 128, float, , s);
}

__attribute__((target("avx2")))
void distance_formula_3d_avx256f(size_t len, float* dst, const float* arrayx, const float* arrayy, const float* arrayz, float x, float y, float z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(256, 256, float, , s);
}

__attribute__((target("avx512f")))
void distance_formula_3d_avx512f(size_t len, float* dst, const float* arrayx, const float* arrayy, const float* arrayz, float x, float y, float z) {
    DISTANCE_FORMULA_3D_AVX_IMPL(512, 512, float, , s);
}

void arrayd_print(size_t len, const double* in) {
    printf("{");
    for (size_t i = 0; i < len; i++) {
        if (i > 0) { printf(", "); }
        printf("%.1f", in[i]);
    }
    printf("}\n");
}

int arrayd_biteq(size_t len, const double* v1, const double* v2)
{
    return memcmp(v1, v2, sizeof(double) * len) == 0;
}

typedef void (*Distance_Formula_3d_Fn)(size_t, double*, const double*, const double*, const double*, double, double, double);

void dispatch_fn_d(void* sv_fn, size_t len_array, double* dst_array_d, size_t argc_array_d, const double *const * argvarrayd, size_t argc_scalar_d, const double* argvscalard)
{
    Distance_Formula_3d_Fn df3dfn = (Distance_Formula_3d_Fn)sv_fn;
    (void)argc_array_d;
    (void)argc_scalar_d;
    assert(argc_array_d == 3);
    assert(argc_scalar_d == 3);
    df3dfn(len_array, dst_array_d, argvarrayd[0], argvarrayd[1], argvarrayd[2], argvscalard[0], argvscalard[1], argvscalard[2]);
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
    static void* fns_d[4] = {(void*)distance_formula_3d_scalard, (void*)distance_formula_3d_avx128d, (void*)distance_formula_3d_avx256d, (void*)distance_formula_3d_avx512d};
    struct Generator_Data gd = {0};
    enum UCAVX_Scalar_Vector_Index idx = ucavx_find_optimal_fn_d(fns_d, dispatch_fn_d, 3, 3, generator_fn_d, &gd, NULL);
    if (idx < 0) {
        printf("error: %s\n", ucavx_str_from_find_optimal_error((enum UCAVX_Find_Optimal_Error)idx));
        return 1;
    }
    printf("%s\n", ucavx_str_from_scalar_vector_index(idx));
    return 0;
}
