#pragma once

#include "std.hpp"

namespace cps {

// NOTE: NEON implementation error is large, about 1e-3, use with caution

// precision: 1e-6
void exp(const float *src, float *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
// precision: 1e-3
void exp(const float16 *src, float16 *dst, int64_t num,
         RunMode mode = RunMode::SIMD);

// precision: 1e-6
void exp(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void exp(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

#if defined __aarch64__
float32x4_t exp(const float32x4_t &_x);
float16x8_t exp(float16x8_t x);
#endif  // __aarch64__

}  // namespace cps
