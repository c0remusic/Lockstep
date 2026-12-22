#pragma once

// SSE2, in which every family's vector code is written: the CPU's own on x64, sse2neon's translation to NEON on ARM64
// (Apple Silicon). SSE2NEON_PRECISE_MINMAX: _mm_min_ps and _mm_max_ps give their second operand for a NaN, as on x64.
// Its shifts and shuffles are macros with a variable _a of their own: one given a variable named _a reads garbage
#if defined(__aarch64__) || defined(_M_ARM64)
#define SSE2NEON_PRECISE_MINMAX 1
#include "../baseLib/sse2neon.h"
#else
#include <emmintrin.h>
#endif
