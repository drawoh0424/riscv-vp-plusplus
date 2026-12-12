#pragma once

#include "std.hpp"

namespace cps {

void ceil(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
void ceil(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

void ceil(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
void ceil(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
