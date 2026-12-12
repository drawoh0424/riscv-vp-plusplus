#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void mish(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
// precision: 1e-3
void mish(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

// precision: 1e-6
void mish(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void mish(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
