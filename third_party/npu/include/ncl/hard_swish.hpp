#pragma once

#include "std.hpp"

namespace cps {

void hardSwish(const float *src, float *dst, int64_t num,
               RunMode mode = RunMode::SIMD);
void hardSwish(const float16 *src, float16 *dst, int64_t num,
               RunMode mode = RunMode::SIMD);

// hardSwish is inplace type operator
void hardSwish(float *src, int64_t num, RunMode mode = RunMode::SIMD);
void hardSwish(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
