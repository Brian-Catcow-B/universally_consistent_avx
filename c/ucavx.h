// Universally Consistent AVX (UCAVX).

// --- PLEASE LEAVE THIS SECTION UNTOUCHED ---
// UCAVX comes with absolutely NO WARRENTY.
// UCAVX comes with the MIT-0 license, copyright 2026 Brian Billman. https://opensource.org/license/mit-0
// Originally written by Brian Billman.
// Original repository at: github.com/brian-catcow-b/universally_consistent_avx
// Do no evil.
// --- END SECTION ---

// --- GENERAL DOCUMETATION ---
// -- MACROS DECLARABLE BEFORE INCLUDING THIS HEADER --
// UCAVX_COMPILE - Specify that this translation unit should compile UCAVX function definitions.
//                 DEFAULT: Off.
// UCAVX_INLINE - Specify that every UCAVX function be inlined with the default
//                implementation being `__attribute__((always_inline)) static inline'.
//                DEFAULT: Off.
//                SEE ALSO: UCAVX_INLINE_IMPL_OVERRIDE.
// UCAVX_INLINE_IMPL_OVERRIDE - define the implementation for inlining UCAVX functions.

#ifndef UCAVX_H
#define UCAVX_H

#define UCAVX_VERSION_MAJOR 0
#define UCAVX_VERSION_MINOR 0
#define UCAVX_VERSION_PATCH 0

//#ifndef UCAVX_EXTERN
//#ifdef __cplusplus
//#define UCAVX_EXTERN extern "C"
//#else
//#define UCAVX_EXTERN extern
//#endif
//#endif // UCAVX_EXTERN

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
#include <string.h>
#include <immintrin.h>

#ifndef UCAVX_ALLOC_SIZE
#define UCAVX_ALLOC_SIZE 4096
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
#define UCAVX_REALLOC(ptr, newlen) realloc(ptr, newlen)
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
__attribute__((always_inline)) static inline void* ucavx_internalhelper_realloc(void* mem, size_t oldlen , size_t newlen) {
#ifndef UCAVX_NO_REALLOC
    (void)oldlen;
    return UCAVX_REALLOC(mem, newlen);
#else
    void* newmem = UCAVX_ALLOC(newlen);
    memmove(newmem, mem, oldlen);
    UCAVX_FREE(mem);
    return newmem;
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
    // syserr
    UCAVX_FOE_BAD_ALLOC = -10000,

    // other
    UCAVX_FOE_GENERATOR_EOD_MISALIGNS_ARRAYS = -20000,
    UCAVX_FOE_GENERATOR_EOD_ON_SCALAR,
    UCAVX_FOE_SVFN_INDEX_0_NULL,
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
    int isendofdata;
};
typedef void (*UCAVX_Dispatch_Fn_D)(void* svfn, size_t lenarray, double* dstarrayd, size_t argcarrayd, double** argvarrayd, size_t argcscalard, double* argvscalard);
typedef struct UCAVX_Generated_Data_D (*UCAVX_Generator_Fn_D)(size_t arrayidx, size_t paramidx, int isarrayparam, void* generatordata);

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
        case UCAVX_FOE_SVFN_INDEX_0_NULL:
            return "scalar vector functions: index 0 was given as NULL";
    }
    return "[UNKNOWN_VALUE]";
}
#else
;
#endif

#if defined(__GNUC__) || defined(__clang__)
__attribute__((target("xsave")))
#endif
UCAVX_INLINE enum UCAVX_Scalar_Vector_Index ucavx_cpuid_highest_avx_capability(enum UCAVX_512_Flags* optional512flagsout)
#ifdef UCAVX_COMPILE
{
    enum UCAVX_Scalar_Vector_Index retval = UCAVX_SVI_SCALAR;
    uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0;
    if (optional512flagsout) { *optional512flagsout = UCAVX_512FLAGS_NONE; }
    // check avx (128)
    ucavx_internalhelper_run_cpuid(0, 0, &eax, &ebx, &ecx, &edx);
    if (eax < 1) {
        // max supported leaf is not big enough to check avx
        return retval;
    }
    ucavx_internalhelper_run_cpuid(1, 0, &eax, &ebx, &ecx, &edx);
    if (!(ecx & (1u << 27))) {
        // os doesn't support OSXSAVE
        return retval;
    }
    if (!(ecx & (1u << 28))) {
        // os doesn't support avx
        return retval;
    }
    uint64_t xcr0 = _xgetbv(0);
    if (!(xcr0 & (1u << 1))) {
        // os doesn't save XMM
        return retval;
    }
    if (!(xcr0 & (1u << 2))) {
        // os doesn't save YMM
        return retval;
    }
    // avx supported
    retval = UCAVX_SVI_AVX128;
    // check avx2 (256)
    ucavx_internalhelper_run_cpuid(0, 0, &eax, &ebx, &ecx, &edx);
    if (eax < 7)
    {
        // max supported leaf is not big enough to check avx2
        return retval;
    }
    ucavx_internalhelper_run_cpuid(7, 0, &eax, &ebx, &ecx, &edx);
    if (!(ebx & (1u << 5))) {
        // avx2 not supported
        return retval;
    }
    // avx2 supported
    retval = UCAVX_SVI_AVX256;
    // check avx512f (512)
    if (!(xcr0 & (1u << 5))) {
        // no opmask k0-k7
        return retval;
    }
    if (!(xcr0 & (1u << 6))) {
        // no ZMM_Hi256
        return retval;
    }
    if (!(xcr0 & (1u << 7))) {
        // no Hi16_ZMM
        return retval;
    }
    if (!(ebx & (1u << 16))) {
        // no 512 Foundation
        return retval;
    }
    retval = UCAVX_SVI_AVX512;
    if (optional512flagsout) {
        *(int*)optional512flagsout |= UCAVX_512FLAGS_F;
        if ((ebx & (1u << 17))) {
            // double and quadword
            *(int*)optional512flagsout |= UCAVX_512FLAGS_DQ;
        }
        if ((ebx & (1u << 28))) {
            // conflict detection
            *(int*)optional512flagsout |= UCAVX_512FLAGS_CD;
        }
        if ((ebx & (1u << 30))) {
            // byte and word
            *(int*)optional512flagsout |= UCAVX_512FLAGS_BW;
        }
        if ((ebx & (1u << 31))) {
            // vector length
            *(int*)optional512flagsout |= UCAVX_512FLAGS_VL;
        }
    }
    return retval;
}
#else
;
#endif

// return - index of svfns that is optimal or a negative number on error according to enum UCAVX_Find_Optimal_Error.
// svfns - scalar vector functions with indeces correlating to enum UCAVX_Scalar_Vector_Index.
// dispatchfn - dispatch function; casts the given function ptr to whatever signature each svfns function has and calls it with the given parameters.
UCAVX_INLINE enum UCAVX_Scalar_Vector_Index ucavx_find_optimal_fn_d(void* svfns[4], UCAVX_Dispatch_Fn_D dispatchfn, size_t numarrays, size_t numscalars, UCAVX_Generator_Fn_D generatorfn, void* generatordata, enum UCAVX_512_Flags* optional512flagsrequired)
#ifdef UCAVX_COMPILE
{
    if (svfns[0] == NULL) {
        return (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_SVFN_INDEX_0_NULL;
    }
    if (svfns[1] == NULL && svfns[2] == NULL && svfns[3] == NULL) {
        return UCAVX_SVI_SCALAR;
    }
    enum UCAVX_512_Flags actual512flags;
    enum UCAVX_Scalar_Vector_Index highestcap;
    if (optional512flagsrequired) {
        highestcap = ucavx_cpuid_highest_avx_capability(&actual512flags);
        if (highestcap == UCAVX_SVI_AVX512 && ((actual512flags & (*optional512flagsrequired)) != actual512flags)) {
            // at least one required 512 flag doesn't exist on this cpu
            highestcap = UCAVX_SVI_AVX256;
        }
    }
    else {
        highestcap = ucavx_cpuid_highest_avx_capability(NULL);
    }
    if (highestcap == UCAVX_SVI_SCALAR) {
        return UCAVX_SVI_SCALAR;
    }
    size_t i;
    size_t paramidx;
    struct UCAVX_Generated_Data_D gendata;
    enum UCAVX_Scalar_Vector_Index retval;
    size_t currentallocsize = UCAVX_ALLOC_SIZE;
    double** argvarrayd = (double**)ucavx_internalhelper_alloc((numarrays + 1) * sizeof(double*));
    double* argvscalard = NULL;
    double* dstscalar = NULL;
    double* dstother = NULL;
    int isarraysizedetermined = 0;
    if (argvarrayd == NULL) {
        retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    argvscalard = (double*)ucavx_internalhelper_alloc((numscalars + 1) * sizeof(double*));
    if (argvscalard == NULL) {
        retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    for (i = 0; i < numarrays + 1; i++) { argvarrayd[i] = NULL; }
    size_t determinedarraysize;
    for (paramidx = 0; paramidx < numarrays; paramidx++) {
        argvarrayd[paramidx] = (double*)ucavx_internalhelper_alloc(sizeof(double) * currentallocsize);
        if (argvarrayd[paramidx] == NULL) {
            retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
            goto cleanup;
        }
        size_t arrayidx = 0;
        while (1) {
            gendata = generatorfn(arrayidx, paramidx, 1, generatordata);
            if (gendata.isendofdata) {
                if (isarraysizedetermined && determinedarraysize != arrayidx) {
                    retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_GENERATOR_EOD_MISALIGNS_ARRAYS;
                    goto cleanup;
                }
                isarraysizedetermined = 1;
                determinedarraysize = arrayidx;
                break;
            }
            if (arrayidx > currentallocsize) {
                size_t nextallocsize;
                if (currentallocsize > (UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES / sizeof(double))) {
                    nextallocsize = currentallocsize + (UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES / sizeof(double));
                } else {
                    nextallocsize = 2 * currentallocsize;
                }
                argvarrayd[paramidx] = (double*)ucavx_internalhelper_realloc(argvarrayd[paramidx], sizeof(double) * currentallocsize, sizeof(double) * nextallocsize);
                if (argvarrayd[paramidx] == NULL) {
                    retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
                    goto cleanup;
                }
                currentallocsize = nextallocsize;
            }
            argvarrayd[paramidx][arrayidx] = gendata.data;
            arrayidx++;
        }
    }
    for (paramidx = 0; paramidx < numscalars; paramidx++) {
        gendata = generatorfn(0, paramidx, 0, generatordata);
        if (gendata.isendofdata) {
            retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_GENERATOR_EOD_ON_SCALAR;
            goto cleanup;
        }
        argvscalard[paramidx] = gendata.data;
    }

    dstscalar = (double*)ucavx_internalhelper_alloc(sizeof(double) * determinedarraysize);
    if (dstscalar == NULL) {
        retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    dispatchfn(svfns[(size_t)UCAVX_SVI_SCALAR], determinedarraysize, dstscalar, numarrays, argvarrayd, numscalars, argvscalard);
    dstother = (double*)ucavx_internalhelper_alloc(sizeof(double) * determinedarraysize);
    if (dstother == NULL) {
        retval = (enum UCAVX_Scalar_Vector_Index)UCAVX_FOE_BAD_ALLOC;
        goto cleanup;
    }
    for (i = (size_t)highestcap; i > (size_t)UCAVX_SVI_SCALAR; i--) {
        if (svfns[i] == NULL) { continue; }
        dispatchfn(svfns[i], determinedarraysize, dstother, numarrays, argvarrayd, numscalars, argvscalard);
        if (memcmp(dstscalar, dstother, sizeof(double) * determinedarraysize) == 0) {
            retval = (enum UCAVX_Scalar_Vector_Index)i;
            goto cleanup;
        }
    }
    retval = UCAVX_SVI_SCALAR;
cleanup:
    for (i = 0; i < numarrays + 1; i++) { ucavx_internalhelper_free(argvarrayd[i]); }
    ucavx_internalhelper_free(argvarrayd);
    ucavx_internalhelper_free(argvscalard);
    ucavx_internalhelper_free(dstscalar);
    ucavx_internalhelper_free(dstother);
    return retval;
}
#else
;
#endif

#endif // UCAVX_H

