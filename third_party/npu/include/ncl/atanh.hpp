#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void atanh(const float *src, float *dst, int64_t num,
           RunMode mode = RunMode::SIMD);
// precision: 1e-3
void atanh(const float16 *src, float16 *dst, int64_t num,
           RunMode mode = RunMode::SIMD);

// precision: 1e-6
void atanh(float *src, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void atanh(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
