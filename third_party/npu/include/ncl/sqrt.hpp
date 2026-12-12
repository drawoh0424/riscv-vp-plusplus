#pragma once

#include "std.hpp"

namespace cps {

void sqrt(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
void sqrt(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

void sqrt(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
void sqrt(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
