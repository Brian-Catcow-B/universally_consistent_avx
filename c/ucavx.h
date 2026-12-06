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
#include <immintrin.h>

#ifdef UCAVX_ULTRA_DEBUG
#include <stdio.h>
#define UCAVX_ULTRA_DEBUG_PRINT(str, ...) printf(str "\n", __VA_ARGS__)
#else
#define UCAVX_ULTRA_DEBUG_PRINT(str, ...)
#endif

#ifndef UCAVX_ALLOC_SIZE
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
__attribute__((always_inline)) static inline void* ucavx_internalhelper_realloc(void* mem,
        size_t
#ifdef UCAVX_NO_REALLOC
        oldlen
#endif
        , size_t newlen) {
#ifndef UCAVX_NO_REALLOC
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

// fn-like macros start

// fn-like macros end

// TYPES

enum UCAVX_Scalar_Vector_Index {
    UCAVX_SVI_SCALAR = 0,
    UCAVX_SVI_AVX128 = 1,
    UCAVX_SVI_AVX256 = 2,
    UCAVX_SVI_AVX512 = 3,
};

struct UCAVX_Generated_Data_D {
    double data;
    int isendofdata;
};
typedef void (*UCAVX_Dispatch_Fn_D)(void* svfn, size_t lenarray, double* dstarrayd, size_t argcarrayd, double** argvarrayd, size_t argcscalard, double* argvscalard);
typedef struct UCAVX_Generated_Data_D (*UCAVX_Generator_Fn_D)(size_t iteridx, size_t arrayidx, size_t paramidx, int isarrayparam, void* generatordata);

// FUNCTIONS

// return - index of svfns that is optimal.
// svfns - scalar vector functions with indeces correlating to enum UCAVX_Scalar_Vector_Index.
// dispatchfn - dispatch function; casts the given function ptr to whatever signature each svfns function has and calls it with the given parameters.
UCAVX_INLINE enum UCAVX_Scalar_Vector_Index ucavx_find_optimal_fn_d(void* svfns[4], UCAVX_Dispatch_Fn_D dispatchfn, size_t numiters, UCAVX_Generator_Fn_D generatorfn, void* generatordata)
#ifdef UCAVX_COMPILE
{

}
#else
;
#endif

#endif // UCAVX_H

