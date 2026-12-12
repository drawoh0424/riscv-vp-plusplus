#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-4
void rsqrt(const float *src, float *dst, int64_t num,
           RunMode mode = RunMode::SIMD);
// precision: 1e-3
void rsqrt(const float16 *src, float16 *dst, int64_t num,
           RunMode mode = RunMode::SIMD);

// precision: 1e-4
void rsqrt(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void rsqrt(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
