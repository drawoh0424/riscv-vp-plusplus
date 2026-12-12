#pragma once

#include "std.hpp"

namespace cps {

void argmin(const int8_t* src, const int* dims, int ndim, int axis,
            int64_t* indices, RunMode mode = RunMode::Naive);
void argmin(const float* src, const int* dims, int ndim, int axis,
            int64_t* indices, RunMode mode = RunMode::Naive);
void argmin(const float16* src, const int* dims, int ndim, int axis,
            int64_t* indices, RunMode mode = RunMode::Naive);

}  // namespace cps
