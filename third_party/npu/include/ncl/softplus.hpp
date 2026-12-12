#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void softplus(const float *src, float *dst, int64_t num,
              RunMode mode = RunMode::SIMD);
// precision: 1e-3
void softplus(const float16 *src, float16 *dst, int64_t num,
              RunMode mode = RunMode::SIMD);

// precision: 1e-6
void softplus(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void softplus(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
