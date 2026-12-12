#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void cosh(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
// precision: 1e-2
void cosh(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

// precision: 1e-6
void cosh(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-2
void cosh(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
