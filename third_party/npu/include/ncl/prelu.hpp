#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void prelu(const float *src, int64_t num, const float *slope, int64_t slope_num,
           float *dst, RunMode mode = RunMode::SIMD);
void prelu(const float16 *src, int64_t num, const float16 *slope,
           int64_t slope_num, float16 *dst, RunMode mode = RunMode::SIMD);

// precision: 1e-3
// prelu is inplace type operator
void prelu(float *src, int64_t num, const float *slope, int64_t slope_num,
           RunMode mode = RunMode::SIMD);
void prelu(float16 *src, int64_t num, const float16 *slope, int64_t slope_num,
           RunMode mode = RunMode::SIMD);

}  // namespace cps
