#pragma once

#include "std.hpp"

namespace cps {

void relu(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
void relu(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

// relu is inplace type operator
void relu(float *src, int64_t num, RunMode mode = RunMode::SIMD);
void relu(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
