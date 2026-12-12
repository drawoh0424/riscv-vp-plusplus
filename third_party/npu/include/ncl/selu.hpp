#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void selu(const float *src, float *dst, int64_t num, float alpha, float gamma,
          RunMode mode = RunMode::SIMD);
void selu(const float16 *src, float16 *dst, int64_t num, float alpha,
          float gamma, RunMode mode = RunMode::SIMD);

// precision: 1e-3
// selu is inplace type operator
void selu(float *src, int64_t num, float alpha, float gamma,
          RunMode mode = RunMode::SIMD);
void selu(float16 *src, int64_t num, float alpha, float gamma,
          RunMode mode = RunMode::SIMD);

}  // namespace cps
