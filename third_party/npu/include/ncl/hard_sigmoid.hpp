#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {
// precision: 1e-6
void hardSigmoid(const float *src, float *dst, int64_t num, float alpha,
                 float beta, RunMode mode = RunMode::SIMD);
// precision: 1e-3
void hardSigmoid(const float16 *src, float16 *dst, int64_t num, float16 alpha,
                 float16 beta, RunMode mode = RunMode::SIMD);

// hardSigmoid is inplace type operator
// precision: 1e-6
void hardSigmoid(float *src, int64_t num, float alpha, float beta,
                 RunMode mode = RunMode::SIMD);
// precision: 1e-3
void hardSigmoid(float16 *src, int64_t num, float16 alpha, float16 beta,
                 RunMode mode = RunMode::SIMD);
}  // namespace cps
