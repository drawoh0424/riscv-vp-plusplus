#pragma once

#include "std.hpp"

namespace cps {

void floor(const float *src, float *dst, int64_t num,
           RunMode mode = RunMode::SIMD);
void floor(const float16 *src, float16 *dst, int64_t num,
           RunMode mode = RunMode::SIMD);

void floor(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
void floor(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
