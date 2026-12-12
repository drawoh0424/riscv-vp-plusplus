#pragma once

#include "std.hpp"

namespace cps {

/* @brief groupNormalization
A groupNormalization function. Carries out group normalization as described in
the paper https://arxiv.org/abs/1803.08494

This operator transforms input according to
y = gamma * (x - mean) / sqrt(variance + epsilon) + beta,

where the mean and variance are computed per instance per group of channels, and
gamma and beta should be specified for each channel. group should be divisible
by the number of channels so that there are an equal number of channels per
group.
*/

// hwc
// precision: 1e-6
void groupNormalization(const float *src, float *dst, const int *dims, int ndim,
                        int group, const float *gamma, const float *beta,
                        float epsilon, RunMode mode = RunMode::SIMD);

// precision: 1e-2
void groupNormalization(const float16 *src, float16 *dst, const int *dims,
                        int ndim, int group, const float16 *gamma,
                        const float16 *beta, float16 epsilon,
                        RunMode mode = RunMode::SIMD);

}  // namespace cps
