#pragma once

#include "std.hpp"

namespace cps {

void square(const float *src, float *dst, int64_t num,
            RunMode mode = RunMode::SIMD);
void square(const float16 *src, float16 *dst, int64_t num,
            RunMode mode = RunMode::SIMD);

void square(float *ptr, int64_t num, RunMode mode = RunMode::SIMD);
void square(float16 *ptr, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
