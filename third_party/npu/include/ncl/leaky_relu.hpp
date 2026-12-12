#pragma once

#include "std.hpp"

namespace cps {

void leakyRelu(const float *src, float *dst, int64_t num, float alpha,
               RunMode mode = RunMode::SIMD);
void leakyRelu(const float16 *src, float16 *dst, int64_t num, float16 alpha,
               RunMode mode = RunMode::SIMD);

// leakyRelu is inplace type operator
void leakyRelu(float *src, int64_t num, float alpha,
               RunMode mode = RunMode::SIMD);
void leakyRelu(float16 *src, int64_t num, float16 alpha,
               RunMode mode = RunMode::SIMD);

}  // namespace cps
