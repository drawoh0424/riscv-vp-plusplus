
#pragma once
#include "misc.hpp"
#include "std.hpp"

namespace cps {

void gridSampleHwc(const float* src, const float* grid, float* dst, int64_t C,
                   int64_t H_in, int64_t W_in, int64_t H_out, int64_t W_out,
                   RunMode mode = RunMode::SIMD);

}  // namespace cps
