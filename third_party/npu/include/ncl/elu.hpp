#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void elu(const float *src, float *dst, int64_t num, float alpha,
         RunMode mode = RunMode::SIMD);
void elu(const float16 *src, float16 *dst, int64_t num, float alpha,
         RunMode mode = RunMode::SIMD);

// precision: 1e-3
// elu is inplace type operator
void elu(float *src, int64_t num, float alpha, RunMode mode = RunMode::SIMD);
void elu(float16 *src, int64_t num, float alpha, RunMode mode = RunMode::SIMD);

}  // namespace cps
