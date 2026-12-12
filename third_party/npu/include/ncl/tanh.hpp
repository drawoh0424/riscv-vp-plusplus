#pragma once

#include "std.hpp"

namespace cps {

#if defined __aarch64__
float32x4_t tanh(float32x4_t x);
#if __ARM_FEATURE_FP16_VECTOR_ARITHMETIC
float16x8_t tanh(float16x8_t x);
#endif
#endif

// precision: 1e-6
void tanh(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
// precision: 1e-3
void tanh(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

// precision: 1e-6
void tanh(float *src, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void tanh(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
