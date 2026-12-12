#pragma once

#include "std.hpp"

namespace cps {

// NOTE: NEON implementation error is large, about 1e-3, use with caution

// general implementation
void reciprocal(const float* src, float* dst, int64_t num,
                RunMode mode = RunMode::SIMD);
void reciprocal(const float16* src, float16* dst, int64_t num,
                RunMode mode = RunMode::SIMD);

// reciprocal is inplace type operator
void reciprocal(float* src, int64_t num, RunMode mode = RunMode::SIMD);
void reciprocal(float16* src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
