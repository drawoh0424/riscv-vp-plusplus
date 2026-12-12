#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void gelu(const float *src, float *dst, int64_t num, bool approximate,
          RunMode mode = RunMode::SIMD);
void gelu(const float16 *src, float16 *dst, int64_t num, bool approximate,
          RunMode mode = RunMode::SIMD);

// precision: 1e-3
// gelu is inplace type operator
void gelu(float *src, int64_t num, bool approximate,
          RunMode mode = RunMode::SIMD);
void gelu(float16 *src, int64_t num, bool approximate,
          RunMode mode = RunMode::SIMD);

}  // namespace cps
