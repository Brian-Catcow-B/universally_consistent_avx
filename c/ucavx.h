// Universally Consistent AVX (UCAVX). NO WARRANTY. MIT-0 license. Copyright 2026 Brian Billman.

// --- PLEASE LEAVE THIS SECTION UNTOUCHED ---
// UCAVX comes with absolutely NO WARRENTY.
// UCAVX comes with the MIT-0 license. https://opensource.org/license/mit-0
// Copyright 2026 Brian Billman.
// Original repository at: github.com/brian-catcow-b/universally_consistent_avx
// Do no evil.
// --- END SECTION ---

// --- DOCUMETATION ---
//
// -- FUNCTIONS (full descriptions available later in file before each function not marked basic here) --
//
// const char* ucavx_str_from_scalar_vector_index(enum UCAVX_Scalar_Vector_Index val)
//     Basic conversion function.
//
// const char* ucavx_str_from_find_optimal_error(enum UCAVX_Find_Optimal_Error val)
//     Basic conversion function.
//
// enum UCAVX_Scalar_Vector_Index ucavx_cpuid_highest_avx_capability(enum UCAVX_512_Flags* optional_512_flags_out)
//     Uses the x86_64 cpuid instruction via intrinsics to determine what the highest avx capabilities are on this CPU.
//
// enum UCAVX_Scalar_Vector_Index ucavx_find_optimal_fn_d(void* sv_fns[4], UCAVX_NONULL UCAVX_Dispatch_Fn_D dispatch_fn, size_t num_arrays, size_t num_scalars, UCAVX_NONULL UCAVX_Generator_Fn_D generator_fn, void* generator_data, enum UCAVX_512_Flags* optional_512_flags_required)
//     Determines the optimal given function of some double-type-oriented algorithm that is implied to be consistent with the given scalar implementation using the given generator to create the test data.
//
// -- MACRO OPTIONS (all optional but usually UCAVX_COMPILE is desired in one translation unit) --
//
// UCAVX_COMPILE
//     Empty define. Specify that this translation unit should compile UCAVX function definitions.
//     DEFAULT: Off.
//
// UCAVX_INLINE
//     Empty define. Specify that every UCAVX function be inlined with the default implementation being __attribute__((always_inline)) static inline.
//     DEFAULT: Off.
//     SEE ALSO: UCAVX_INLINE_IMPL_OVERRIDE.
//
// UCAVX_INLINE_IMPL_OVERRIDE
//     Impl define. Define the implementation for inlining UCAVX functions.
//
// UCAVX_NONULL
//     Impl define. Specify what should be given before a pointer argument.
//     DEFAULT: Empty.
//
// UCAVX_INITIAL_ALLOC_SIZE
//     Impl define (integer literal). Specify what the initial allocation size should be.
//     DEFAULT: 4096.
//
// UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES
//     Impl define (integer literal). Specify the max number of bytes to increase an allocation by with one realloc call.
//     DEFAULT: 100MB.
//
// UCAVX_ALLOC(len)
//     Impl define fn-like(size_t len). Specify implementation of allocation function.
//     DEFAULT: malloc(len)
//
// UCAVX_REALLOC(ptr, newlen)
//     Impl define fn-like(void* ptr, size_t newlen). Specify implementation of re-allocation function.
//     DEFAULT: realloc(ptr, newlen).
//     SEE ALSO: UCAVX_NO_REALLOC.
//
// UCAVX_NO_REALLOC
//     Empty define. Specify that no realloc function is to be used, and that instead we use UCAVX_ALLOC, memmove, and UCAVX_FREE.
//
// UCAVX_FREE(ptr)
//     Impl define fn-like(void* ptr). Specify implementation of free function.
//     DEFAULT: free(ptr)

#ifndef UCAVX_H
#define UCAVX_H

#define UCAVX_VERSION_MAJOR 0
#define UCAVX_VERSION_MINOR 0
#define UCAVX_VERSION_PATCH 0

#define UCAVX_VERSION_LT(major, minor, patch) ((UCAVX_VERSION_MAJOR < major) || (UCAVX_VERSION_MAJOR == major && UCAVX_VERSION_MINOR < minor) || (UCAVX_VERSION_MAJOR == major && UCAVX_VERSION_MINOR == minor && UCAVX_VERSION_PATCH < patch))
#define UCAVX_VERSION_GT(major, minor, patch) ((UCAVX_VERSION_MAJOR > major) || (UCAVX_VERSION_MAJOR == major && UCAVX_VERSION_MINOR > minor) || (UCAVX_VERSION_MAJOR == major && UCAVX_VERSION_MINOR == minor && UCAVX_VERSION_PATCH > patch))
#define UCAVX_VERSION_LE(major, minor, patch) (!UCAVX_VERSION_GT(major, minor, patch))
#define UCAVX_VERSION_GE(major, minor, patch) (!UCAVX_VERSION_LT(major, minor, patch))
#define UCAVX_VERSION_EQ(major, minor, patch) ((UCAVX_VERSION_MAJOR == major && UCAVX_VERSION_MINOR == minor && UCAVX_VERISON_PATCH == patch))

#ifndef UCAVX_NONULL
#define UCAVX_NONULL
#endif // UCAVX_NONULL

#ifndef UCAVX_INLINE
#define UCAVX_INLINE
#else
#undef UCAVX_INLINE
#define UCAVX_COMPILE
#ifndef UCAVX_INLINE_IMPL_OVERRIDE
#define UCAVX_INLINE __attribute__((always_inline)) static inline
#else
#define UCAVX_INLINE UCAVX_INLINE_IMPL_OVERRIDE
#endif // UCAVX_INLINE_IMPL_OVERRIDE
#endif // UCAVX_INLINE

#include <stdint.h>
#ifdef UCAVX_COMPILE
#include <string.h>
#include <immintrin.h>
#endif

#ifndef UCAVX_INITIAL_ALLOC_SIZE
#define UCAVX_INITIAL_ALLOC_SIZE 4096
#endif

#ifndef UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES
#define UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES (100 * 1024 * 1024)
#endif

#ifndef UCAVX_ALLOC
#include <stdlib.h>
#define UCAVX_ALLOC(len) malloc(len)
#endif

#ifndef UCAVX_NO_REALLOC
#ifndef UCAVX_REALLOC
#include <stdlib.h>
#define UCAVX_REALLOC(ptr, new_len) realloc(ptr, new_len)
#endif
#endif

#ifndef UCAVX_FREE
#include <stdlib.h>
#define UCAVX_FREE(ptr) free(ptr)
#endif

// INTERNAL HELPER FUNCTIONS

__attribute__((always_inline)) static inline void* ucavx_internalhelper_alloc(size_t len) {
    return UCAVX_ALLOC(len);
}
__attribute__((always_inline)) static inline void* ucavx_internalhelper_realloc(void* mem, size_t old_len , size_t new_len) {
#ifndef UCAVX_NO_REALLOC
    (void)old_len;
    return UCAVX_REALLOC(mem, new_len);
#else
    void* new_mem = UCAVX_ALLOC(new_len);
    memmove(new_mem, mem, old_len);
    UCAVX_FREE(mem);
    return new_mem;
#endif
}
__attribute__((always_inline)) static inline void ucavx_internalhelper_free(void* mem) {
    UCAVX_FREE(mem);
}

#ifdef UCAVX_COMPILE
#if defined(_MSC_VER)
#include <intrin.h>
#else // defined(__GNUC__) || defined(__clang__)
#include <cpuid.h>
#endif
#endif

__attribute__((always_inline)) static inline void ucavx_internalhelper_run_cpuid(uint32_t leaf, uint32_t subleaf, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx) {
#if defined(_MSC_VER)
    int info[4];
    __cpuidex(info, leaf, subleaf);
    *eax = info[0];
    *ebx = info[1];
    *ecx = info[2];
    *edx = info[3];
#else // defined(__GNUC__) || defined(__clang__)
    __cpuid_count(leaf, subleaf, *eax, *ebx, *ecx, *edx);
#endif
}

// fn-like macros start

// fn-like macros end

// TYPES

enum UCAVX_Scalar_Vector_Index {
    UCAVX_SVI_SCALAR = 0,
    UCAVX_SVI_AVX128 = 1,
    UCAVX_SVI_AVX256 = 2,
    UCAVX_SVI_AVX512 = 3,
};
enum UCAVX_Find_Optimal_Error {
    // sys err
    UCAVX_FOE_BAD_ALLOC = -10000,

    // other
    UCAVX_FOE_GENERATOR_EOD_MISALIGNS_ARRAYS = -20000,
    UCAVX_FOE_GENERATOR_EOD_ON_SCALAR,
    UCAVX_FOE_SV_FNS_INDEX_0_NULL,
};
enum UCAVX_512_Flags {
    UCAVX_512FLAGS_NONE = 0,
    UCAVX_512FLAGS_F = 1u << 0,
    UCAVX_512FLAGS_DQ = 1u << 1,
    UCAVX_512FLAGS_CD = 1u << 2,
    UCAVX_512FLAGS_BW = 1u << 3,
    UCAVX_512FLAGS_VL = 1u << 4,
};

struct UCAVX_Generated_Data_D {
    double data;
    int is_end_of_data;
};

// Desc: A dispatch function should be defined by the user of ucavx in order to call into each of the sv_fns in ucavx_find_optimal_fn_d.
// sv_fn: The scalar vector function to be cast to the right signature and called. sv_fn could be any of the 4 indeces of sv_fns from ucavx_find_optimal_fn_d.
// len_array: The length of each array, including dst_array_d and every index of argv_array_d.
// dst_array_d: The destination array that should have every double in range [0, len_array) set by sv_fn.
// argc_array_d: The argument count of argv_array_d, indicating that argv_array_d can be indexed anywhere in range [0, argc_array_d) to obtain a valid array of doubles.
// argv_array_d: The argument vector of arrays of doubles. Each array of doubles is valid in range [0, len_array). argv_array_d is also NULL terminated.
// argc_scalar_d: The argument count of argv_scalar_d, indicating that argv_scalar_d can be indexed anywhere in range [0, argc_scalar_d) to obtain a valid array of doubles.
// argv_scalar_d: The argument vector of scalars type double.
typedef void (*UCAVX_Dispatch_Fn_D)(void* sv_fn, size_t len_array, double* dst_array_d, size_t argc_array_d, const double *const * argv_array_d, size_t argc_scalar_d, const double* argv_scalar_d);

// Desc: A generator function should be defined by the user of ucavx in order to create the data for testing sv_fns in ucavx_find_optimal_fn_d.
// returns: The generated data or end of data (eod).
// array_idx: The index into whatever array we are working with or 0 if we are working with a scalar, depending on is_array_param. Eod must be returned at the same array_idx within each call to ucavx_find_optimal_fn_d (which calls this generator function until eod is returned for each param_idx with is_array_param true).
// param_idx: The index into whatever array parameter or scalar parameter, depending on is_array_param.
// is_array_param: Boolean indication as to whether or not we are generating one of the array parameters (true) or one of the scalar parameters (false). If it is a scalar parameter, the return must not be eod and array_idx will be 0.
// generator_data: Optional, arbitrary data that is passed through from ucavx_find_optimal_fn_d.
typedef struct UCAVX_Generated_Data_D (*UCAVX_Generator_Fn_D)(size_t array_idx, size_t param_idx, int is_array_param, void* generator_data);

// FUNCTIONS

UCAVX_INLINE const char* ucavx_str_from_scalar_vector_index(enum UCAVX_Scalar_Vector_Index val)
#ifdef UCAVX_COMPILE
{
    switch (val) {
        case UCAVX_SVI_SCALAR:
            return "scalar";
        case UCAVX_SVI_AVX128:
            return "avx128";
        case UCAVX_SVI_AVX256:
            return "avx256";
        case UCAVX_SVI_AVX512:
            return "avx512";
    }
    return "[UNKNOWN_VALUE]";
}
#else
;
#endif

UCAVX_INLINE const char* ucavx_str_from_find_optimal_error(enum UCAVX_Find_Optimal_Error val)
#ifdef UCAVX_COMPILE
{
    switch (val) {
        case UCAVX_FOE_BAD_ALLOC:
            return "bad alloc";
        case UCAVX_FOE_GENERATOR_EOD_MISALIGNS_ARRAYS:
            return "generator: end of data misaligns arrays";
        case UCAVX_FOE_GENERATOR_EOD_ON_SCALAR:
            return "generator: end of data given on scalar";
        case UCAVX_FOE_SV_FNS_INDEX_0_NULL:
            return "scalar vector functions: index 0 was given as NULL";
    }
    return "[UNKNOWN_VALUE]";
}
#else
;
#endif

#if defined(__GNUC__) || defined(__clang__)
#define UCAVX_MAYBE_XSAVE __attribute__((target("xsave")))
#else
#define UCAVX_MAYBE_XSAVE
#endif

// Desc: Utilize cpuid via intrinsics to determine the highest avx capability this CPU has.
// returns: Enumerator corresponding to the highest avx capability, if any.
// optional_512_flags_out: Can be NULL. If not NULL: value set to 0 if return is not UCAVX_SVI_AVX512 and set to the avx512 flags otherwise.
UCAVX_MAYBE_XSAVE UCAVX_INLINE enum UCAVX_Scalar_Vector_Index ucavx_cpuid_highest_avx_capability(enum UCAVX_512_Flags* optional_512_flags_out)
#ifdef UCAVX_COMPILE
{
    enum UCAVX_Scalar_Vector_Index ret_val = UCAVX_SVI_SCALAR;
    uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0;
    if (optional_512_flags_out) { *optional_512_flags_out = UCAVX_512FLAGS_NONE; }
    // check avx (128)
    ucavx_internalhelper_run_cpuid(0, 0, &eax, &ebx, &ecx, &edx);
    if (eax < 1) {
        // max supported leaf is not big enough to check avx
        return ret_val;
    }
    ucavx_internalhelper_run_cpuid(1, 0, &eax, &ebx, &ecx, &edx);
    if (!(ecx & (1u << 27))) {
        // os doesn't support OSXSAVE
        return ret_val;
    }
    if (!(ecx & (1u << 28))) {
        // os doesn't support avx
        return ret_val;
    }
    uint64_t xcr0 = _xgetbv(0);
    if (!(xcr0 & (1u << 1))) {
        // os doesn't save XMM
        return ret_val;
    }
    if (!(xcr0 & (1u << 2))) {
        // os doesn't save YMM
        return ret_val;
    }
    // avx supported
    ret_val = UCAVX_SVI_AVX128;
    // check avx2 (256)
    ucavx_internalhelper_run_cpuid(0, 0, &eax, &ebx, &ecx, &edx);
    if (eax < 7)
    {
        // max supported leaf is not big enough to check avx2
        return ret_val;
    }
    ucavx_internalhelper_run_cpuid(7, 0, &eax, &ebx, &ecx, &edx);
    if (!(ebx & (1u << 5))) {
        // avx2 not supported
        return ret_val;
    }
    // avx2 supported
    ret_val = UCAVX_SVI_AVX256;
    // check avx512f (512)
    if (!(xcr0 & (1u << 5))) {
        // no opmask k0-k7
        return ret_val;
    }
    if (!(xcr0 & (1u << 6))) {
        // no ZMM_Hi256
        return ret_val;
    }
    if (!(xcr0 & (1u << 7))) {
        // no Hi16_ZMM
        return ret_val;
    }
    if (!(ebx & (1u << 16))) {
        // no 512 Foundation
        return ret_val;
    }
    ret_val = UCAVX_SVI_AVX512;
    if (optional_512_flags_out) {
        *(int*)optional_512_flags_out |= UCAVX_512FLAGS_F;
        if ((ebx & (1u << 17))) {
            // double and quadword
            *(int*)optional_512_flags_out |= UCAVX_512FLAGS_DQ;
        }
        if ((ebx & (1u << 28))) {
            // conflict detection
            *(int*)optional_512_flags_out |= UCAVX_512FLAGS_CD;
        }
        if ((ebx & (1u << 30))) {
            // byte and word
            *(int*)optional_512_flags_out |= UCAVX_512FLAGS_BW;
        }
        if ((ebx & (1u << 31))) {
            // vector length
            *(int*)optional_512_flags_out |= UCAVX_512FLAGS_VL;
        }
    }
    return ret_val;
}
#else
;
#endif

// Desc: Determines the optimal given function of some double-type-oriented algorithm that is implied to be consistent with the given scalar implementation using the given generator to create the test data.
// return: Index of sv_fns that is optimal and consistent with the given scalar implementation according to enum UCAVX_Scalar_Vector_Index or a negative number on error according to enum UCAVX_Find_Optimal_Error.
// sv_fns: Scalar vector functions with indeces correlating to enum UCAVX_Scalar_Vector_Index, each implementing the same functionality with the same function signature but with differing levels of avx utilized. Each index is nullable except index UCAVX_SVI_SCALAR (0). This function will not call any sv_fns that are outside this CPU's scope of AVX capabilities, indicated by ucavx_cpuid_highest_avx_capability and the index into sv_fns.
// dispatch_fn: Dispatch function casts the given function ptr to whatever signature each sv_fns function has and calls it with the given parameters. See the typedef for UCAVX_Dispatch_Fn_D for more information.
// num_arrays: The number of arrays of double necessary for a call to any index into sv_fns.
// num_scalars: The number of scalars of double necessary for a call to any index into sv_fns.
// generator_fn: Generator function generates double values or indicates end of data according to the parameters given to it. See the typedef for UCAVX_Generator_Fn_D for more information.
// generator_data: Generator data is an optional void pointer that gets passed to generator_fn every time it's called.
// optional_512_flags_required: avx512 has various feature flags (see enum UCAVX_512_Flags), so if sv_fns[UCAVX_SVI_AVX512] requires special flags (beyond Foundation, which is guaranteed if avx512 is applicable), pass those flags in via this parameter. Otherwise, pass NULL. Note: The Foundation flag is required for avx512, so UCAVX_SVI_AVX512 will never be returned if the CPU doesn't have avx512f.
UCAVX_INLINE enum UCAVX_Scalar_Vector_Index ucavx_find_optimal_fn_d(void* sv_fns[4], UCAVX_NONULL UCAVX_Dispatch_Fn_D dispatch_fn, size_t num_arrays, size_t num_scalars, UCAVX_NONULL UCAVX_Generator_Fn_D generator_fn, void* generator_data, enum UCAVX_512_Flags* optional_512_flags_required)
#ifdef UCAVX_COMPILE
{
    if (sv_fns[0] == NULL) {
        return (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_SV_FNS_INDEX_0_NULL;
    }
    if (sv_fns[1] == NULL && sv_fns[2] == NULL && sv_fns[3] == NULL) {
        return UCAVX_SVI_SCALAR;
    }
    enum UCAVX_512_Flags actual_512_flags;
    enum UCAVX_Scalar_Vector_Index highest_cap;
    if (optional_512_flags_required) {
        highest_cap = ucavx_cpuid_highest_avx_capability(&actual_512_flags);
        if (highest_cap == UCAVX_SVI_AVX512 && ((actual_512_flags & (*optional_512_flags_required)) != actual_512_flags)) {
            // at least one required 512 flag doesn't exist on this cpu
            highest_cap = UCAVX_SVI_AVX256;
        }
    }
    else {
        highest_cap = ucavx_cpuid_highest_avx_capability(NULL);
    }
    if (highest_cap == UCAVX_SVI_SCALAR) {
        return UCAVX_SVI_SCALAR;
    }
    int early_exit_all_available_fns_null = 1;
    for (int i = (int)UCAVX_SVI_SCALAR + 1; i <= (int)highest_cap; i++) {
        if (sv_fns[i]) {
            early_exit_all_available_fns_null = 0;
            break;
        }
    }
    if (early_exit_all_available_fns_null) {
        return UCAVX_SVI_SCALAR;
    }
    size_t i;
    size_t param_idx;
    struct UCAVX_Generated_Data_D gen_data;
    enum UCAVX_Scalar_Vector_Index ret_val;
    size_t current_alloc_size = UCAVX_INITIAL_ALLOC_SIZE;
    double** argv_array_d = (double**)ucavx_internalhelper_alloc((num_arrays + 1) * sizeof(double*));
    double* argv_scalar_d = NULL;
    double* dst_scalar_d = NULL;
    double* dst_other_d = NULL;
    int is_array_size_determined = 0;
    if (argv_array_d == NULL) {
        ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    argv_scalar_d = (double*)ucavx_internalhelper_alloc((num_scalars + 1) * sizeof(double*));
    if (argv_scalar_d == NULL) {
        ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    for (i = 0; i < num_arrays + 1; i++) { argv_array_d[i] = NULL; }
    size_t determined_array_size;
    for (param_idx = 0; param_idx < num_arrays; param_idx++) {
        argv_array_d[param_idx] = (double*)ucavx_internalhelper_alloc(sizeof(double) * current_alloc_size);
        if (argv_array_d[param_idx] == NULL) {
            ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
            goto cleanup;
        }
        size_t array_idx = 0;
        while (1) {
            gen_data = generator_fn(array_idx, param_idx, 1, generator_data);
            if (gen_data.is_end_of_data) {
                if (is_array_size_determined && determined_array_size != array_idx) {
                    ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_GENERATOR_EOD_MISALIGNS_ARRAYS;
                    goto cleanup;
                }
                is_array_size_determined = 1;
                determined_array_size = array_idx;
                break;
            }
            if (array_idx > current_alloc_size) {
                size_t next_alloc_size;
                if (current_alloc_size > (UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES / sizeof(double))) {
                    next_alloc_size = current_alloc_size + (UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES / sizeof(double));
                } else {
                    next_alloc_size = 2 * current_alloc_size;
                }
                argv_array_d[param_idx] = (double*)ucavx_internalhelper_realloc(argv_array_d[param_idx], sizeof(double) * current_alloc_size, sizeof(double) * next_alloc_size);
                if (argv_array_d[param_idx] == NULL) {
                    ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
                    goto cleanup;
                }
                current_alloc_size = next_alloc_size;
            }
            argv_array_d[param_idx][array_idx] = gen_data.data;
            array_idx++;
        }
    }
    for (param_idx = 0; param_idx < num_scalars; param_idx++) {
        gen_data = generator_fn(0, param_idx, 0, generator_data);
        if (gen_data.is_end_of_data) {
            ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_GENERATOR_EOD_ON_SCALAR;
            goto cleanup;
        }
        argv_scalar_d[param_idx] = gen_data.data;
    }

    dst_scalar_d = (double*)ucavx_internalhelper_alloc(sizeof(double) * determined_array_size);
    if (dst_scalar_d == NULL) {
        ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    dispatch_fn(sv_fns[(size_t)UCAVX_SVI_SCALAR], determined_array_size, dst_scalar_d, num_arrays, (const double *const *)argv_array_d, num_scalars, argv_scalar_d);
    dst_other_d = (double*)ucavx_internalhelper_alloc(sizeof(double) * determined_array_size);
    if (dst_other_d == NULL) {
        ret_val = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    for (i = (size_t)highest_cap; i > (size_t)UCAVX_SVI_SCALAR; i--) {
        if (sv_fns[i] == NULL) { continue; }
        dispatch_fn(sv_fns[i], determined_array_size, dst_other_d, num_arrays, (const double *const *)argv_array_d, num_scalars, argv_scalar_d);
        if (memcmp(dst_scalar_d, dst_other_d, sizeof(double) * determined_array_size) == 0) {
            ret_val = (enum UCAVX_Scalar_Vector_Index)i;
            goto cleanup;
        }
    }
    ret_val = UCAVX_SVI_SCALAR;
cleanup:
    for (i = 0; i < num_arrays + 1; i++) { ucavx_internalhelper_free(argv_array_d[i]); }
    ucavx_internalhelper_free(argv_array_d);
    ucavx_internalhelper_free(argv_scalar_d);
    ucavx_internalhelper_free(dst_scalar_d);
    ucavx_internalhelper_free(dst_other_d);
    return ret_val;
}
#else
;
#endif

#endif // UCAVX_H

