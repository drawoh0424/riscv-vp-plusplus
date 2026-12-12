#pragma once

#include "std.hpp"

namespace cps {

// NOTE: NEON implementation error is large, about 1e-6 for float type , 1e-2
// for float16 type, use with caution

void tan(const float *src, float *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
void tan(const float16 *src, float16 *dst, int64_t num,
         RunMode mode = RunMode::SIMD);

void tan(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
void tan(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

#if defined __aarch64__
float32x4_t tan(float32x4_t x);
#if __ARM_FEATURE_FP16_VECTOR_ARITHMETIC
float16x8_t tan(float16x8_t x);
#endif  // __ARM_FEATURE_FP16_VECTOR_ARITHMETIC
#endif  // __aarch64__

}  // namespace cps
