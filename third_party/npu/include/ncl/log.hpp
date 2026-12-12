#pragma once

#include "std.hpp"

namespace cps {

#if defined __aarch64__
float32x4_t log(float32x4_t x);
#if __ARM_FEATURE_FP16_VECTOR_ARITHMETIC
float16x8_t log(float16x8_t x);
#endif  // __ARM_FEATURE_FP16_VECTOR_ARITHMETIC
#endif  // __aarch64__

// precision: 1e-6
void log(const float *src, float *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
// precision: 1e-3
void log(const float16 *src, float16 *dst, int64_t num,
         RunMode mode = RunMode::SIMD);

// precision: 1e-6
void log(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void log(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
