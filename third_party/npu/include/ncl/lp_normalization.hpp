#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void lpNormalization(const float *src, float *dst, const int *dims, int ndim,
                     int axis, int p, RunMode mode = RunMode::SIMD);

// precision: 1e-3
void lpNormalization(const float16 *src, float16 *dst, const int *dims,
                     int ndim, int axis, int p, RunMode mode = RunMode::SIMD);

// lpNormalization is inplace type operator
// precision: 1e-6
void lpNormalization(float *src, const int *dims, int ndim, int axis, int p,
                     RunMode mode = RunMode::SIMD);

// precision: 1e-3
void lpNormalization(float16 *src, const int *dims, int ndim, int axis, int p,
                     RunMode mode = RunMode::SIMD);

}  // namespace cps
