# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Compiler compatibility: gcc, clang.
- Function `ucavx_str_from_scalar_vector_index`.
- Function `ucavx_str_from_find_optimal_error`.
- Function `ucavx_cpuid_highest_avx_capability`.
- Function `ucavx_find_optimal_fn_d`.
- Macro option `UCAVX_COMPILE`.
- Macro option `UCAVX_INLINE`.
- Macro option `UCAVX_INLINE_IMPL_OVERRIDE`.
- Macro option `UCAVX_NONULL`.
- Macro option `UCAVX_INITIAL_ALLOC_SIZE`.
- Macro option `UCAVX_MAX_REALLOC_SIZE_JUMP_BYTES`.
- Macro option `UCAVX_ALLOC(len)`.
- Macro option `UCAVX_REALLOC(ptr, newlen)`.
- Macro option `UCAVX_NO_REALLOC`.
- Macro option `UCAVX_FREE(ptr)`.
- Define `UCAVX_VERSION_MAJOR`.
- Define `UCAVX_VERSION_MINOR`.
- Define `UCAVX_VERSION_PATCH`.
- Defines for UCAVX version comparisons.

