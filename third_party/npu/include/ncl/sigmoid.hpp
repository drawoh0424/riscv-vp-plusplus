
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

// NOTE: NEON implementation error is large, about 1e-3, use with caution

float sigmoid(float value);
float16 sigmoid(float16 value);

void sigmoid(const float* src, float* dst, int64_t num,
             RunMode mode = RunMode::SIMD);

void sigmoid(const float16* src, float16* dst, int64_t num,
             RunMode mode = RunMode::SIMD);

void sigmoid(float* src, int64_t num, RunMode mode = RunMode::SIMD);

void sigmoid(float16* src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
