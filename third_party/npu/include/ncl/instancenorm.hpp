
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

// precision: 1e-6
void instancenormChw(const float *src, float *dst, const int *dims, int ndim,
                     const float *gamma, const float *beta, float epsilon,
                     RunMode mode = RunMode::SIMD);

// precision: 1e-2
void instancenormChw(const float16 *src, float16 *dst, const int *dims,
                     int ndim, const float16 *gamma, const float16 *beta,
                     float epsilon, RunMode mode = RunMode::SIMD);

// precision: 1e-6
void instancenormHwc(const float *src, float *dst, const int *dims, int ndim,
                     const float *gamma, const float *beta, float epsilon,
                     RunMode mode = RunMode::SIMD);

// precision: 1e-2
void instancenormHwc(const float16 *src, float16 *dst, const int *dims,
                     int ndim, const float16 *gamma, const float16 *beta,
                     float epsilon, RunMode mode = RunMode::SIMD);

}  // namespace cps
