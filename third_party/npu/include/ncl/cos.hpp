#pragma once

#include "std.hpp"

namespace cps {

#if defined __aarch64__
float32x4_t cos(float32x4_t x);
#endif

// precision: 1e-6
void cos(const float *src, float *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
// precision: 1e-6
void cos(const float16 *src, float16 *dst, int64_t num,
         RunMode mode = RunMode::SIMD);

// cos is inplace type operator
// precision: 1e-6
void cos(float *src, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-6
void cos(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
