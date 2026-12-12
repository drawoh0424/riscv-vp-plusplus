
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {
enum class ReduceType { min, max, mean, sum, prod, l2 };

// precision: 1e-6
void reduce(const float* src, float* dst, const int* dims, int ndim,
            const int* axes, int axes_ndim, ReduceType type,
            RunMode mode = RunMode::SIMD);

// precision: 1e-3
void reduce(const float16* src, float16* dst, const int* dims, int ndim,
            const int* axes, int axes_ndim, ReduceType type,
            RunMode mode = RunMode::SIMD);
}  // namespace cps
