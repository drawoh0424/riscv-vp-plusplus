
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void l2normalHwc(const float* src, float* dst, size_t hw_length, size_t c,
                 RunMode mode = RunMode::SIMD);

}  // namespace cps
