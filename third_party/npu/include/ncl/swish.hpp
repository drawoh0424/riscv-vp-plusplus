#pragma once
#include "std.hpp"

namespace cps {
// precision: 1e-6
void swish(const float *src, float *dst, int64_t num,
           RunMode mode = RunMode::SIMD);
// precision: 1e-3
void swish(const float16 *src, float16 *dst, int64_t num,
           RunMode mode = RunMode::SIMD);

// Swish is inplace type operator
// precision: 1e-6
void swish(float *src, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void swish(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);
}  // namespace cps