
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void clip(const int8_t *src, int8_t *dst, int num, int8_t min, int8_t max,
          RunMode mode = RunMode::SIMD);
void clip(const uint8_t *src, uint8_t *dst, int num, uint8_t min, uint8_t max,
          RunMode mode = RunMode::SIMD);
void clip(const int32_t *src, int32_t *dst, int num, int32_t min, int32_t max,
          RunMode mode = RunMode::SIMD);
void clip(const uint32_t *src, uint32_t *dst, int num, uint32_t min,
          uint32_t max, RunMode mode = RunMode::SIMD);
void clip(const float *src, float *dst, int num, float min, float max,
          RunMode mode = RunMode::SIMD);

}  // namespace cps
