# Universally Consistent AVX (UCAVX)

WORK IN PROGRESS

UCAVX is a single C header library with asm implementation files. It gives users the capability to help ensure identical program behavior across different CPUs while leveraging the most efficient SIMD AVX instructions where possible.

## Purpose

Some SIMD instructions are inconsistent across CPU implementations between AMD and Intel. Some older Intel CPUs even behave differently on certain SIMD instructions relative to newer Intel CPUs.

UCAVX seeks to remedy this by providing a way to quickly, dynamically determine if the CPU's SIMD instructions are behaving identically to their scalar implementation counterparts, resulting in an easy way to set global function pointer(s) to the most optimal, accurate implementation.

## Support

### OS

Windows, Linux.

No testing on MacOS/OSX has been done. It may work, but no guarantees.

### Compiler

gcc, clang.

planned: msvc.

## License

UCAVX comes with the MIT-0 license and NO WARRENTY. See LICENSE for more details.

Do no evil.

## Credits

Written by Brian Billman. Original repository of Universally Consistent AVX (UCAVX) found at [github.com/brian-catcow-b](github.com/brian-catcow-b/universally_consistent_avx).
