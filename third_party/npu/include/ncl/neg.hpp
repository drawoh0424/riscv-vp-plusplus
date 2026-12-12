#pragma once

#include "std.hpp"

namespace cps {

void neg(const float *src, float *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
void neg(const float16 *src, float16 *dst, int64_t num,
         RunMode mode = RunMode::SIMD);

void neg(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
void neg(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
