#pragma once

#include "std.hpp"

namespace cps {

void abs(const int8_t *src, int8_t *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
void abs(const float *src, float *dst, int64_t num,
         RunMode mode = RunMode::SIMD);
void abs(const float16 *src, float16 *dst, int64_t num,
         RunMode mode = RunMode::SIMD);

void abs(int8_t *src, int64_t num, RunMode mode = RunMode::SIMD);
void abs(float *src, int64_t num, RunMode mode = RunMode::SIMD);
void abs(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps