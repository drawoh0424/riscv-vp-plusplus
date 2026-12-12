#pragma once

#include "std.hpp"

namespace cps {

#if defined __aarch64__
void metaAsinAcos(float32x4_t x, float32x4_t *yasin, float32x4_t *yacos);
float32x4_t asin(float32x4_t x);
#endif

// precision: 1e-6
void asin(const float *src, float *dst, int64_t num,
          RunMode mode = RunMode::SIMD);
// precision: 1e-6
void asin(const float16 *src, float16 *dst, int64_t num,
          RunMode mode = RunMode::SIMD);

// asin is inplace type operator
// precision: 1e-6
void asin(float *src, int64_t num, RunMode mode = RunMode::SIMD);
// precision: 1e-6
void asin(float16 *src, int64_t num, RunMode mode = RunMode::SIMD);

}  // namespace cps
