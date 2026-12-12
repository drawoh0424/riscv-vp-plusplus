#pragma once

#include "std.hpp"

namespace cps {

void relu6(const float *src, float *dst, int64_t num,
           RunMode mode = RunMode::SIMD);
void relu6(const float16 *src, float16 *dst, int64_t num,
           RunMode mode = RunMode::SIMD);

// relu6 is inplace type operator
void relu6(float *src, int64_t num, RunMode mode = RunMode::SIMD);
void relu6(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
