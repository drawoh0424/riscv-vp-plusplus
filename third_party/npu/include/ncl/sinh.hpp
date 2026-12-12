#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void sinh(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
// precision: 1e-2
void sinh(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

// precision: 1e-6
void sinh(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-2
void sinh(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
