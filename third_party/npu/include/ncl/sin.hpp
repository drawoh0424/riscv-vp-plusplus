#pragma once

#include "std.hpp"

namespace cps {

#if defined __aarch64__
void metaSinCos(float32x4_t x, float32x4_t *ysin, float32x4_t *ycos);
#if __ARM_FEATURE_FP16_VECTOR_ARITHMETIC
void metaSinCos(float16x8_t x, float16x8_t *ysin, float16x8_t *ycos);
#endif  // __ARM_FEATURE_FP16_VECTOR_ARITHMETIC
float32x4_t sin(float32x4_t x);
#endif  // __aarch64__

// precision: 1e-6
void sin(const float *src, float *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
// precision: 1e-6
void sin(const float16 *src, float16 *dst, int64_t num,
         RunMode mode = RunMode::SIMD);

// sin is inplace type operator
// precision: 1e-6
void sin(float *src, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-6
void sin(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
