#pragma once

#include "std.hpp"

namespace cps {

// precision: 1e-6
void softmax(const float *src, float *dst, const int *dims, int ndim, int axis,
             RunMode mode = RunMode::SIMD);
// precision: 1e-2
void softmax(const float16 *src, float16 *dst, const int *dims, int ndim,
             int axis, RunMode mode = RunMode::SIMD);

// inplace
// precision: 1e-6
void softmax(float *src, const int *dims, int ndim, int axis,
             RunMode mode = RunMode::SIMD);
// precision: 1e-2
void softmax(float16 *src, const int *dims, int ndim, int axis,
             RunMode mode = RunMode::SIMD);

}  // namespace cps
