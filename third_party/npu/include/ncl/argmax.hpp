#pragma once

#include "std.hpp"

namespace cps {

void argmax(const int8_t* src, const int* dims, int ndim, int axis,
            int64_t* indices, RunMode mode = RunMode::Naive);
void argmax(const float* src, const int* dims, int ndim, int axis,
            int64_t* indices, RunMode mode = RunMode::Naive);
void argmax(const float16* src, const int* dims, int ndim, int axis,
            int64_t* indices, RunMode mode = RunMode::Naive);
void argmax(const int32_t* src, const int* dims, int ndim, int axis,
            int64_t* indices, RunMode mode = RunMode::Naive);

}  // namespace cps
