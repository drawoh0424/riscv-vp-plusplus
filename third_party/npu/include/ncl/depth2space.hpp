
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void depth2spaceHwc(const float* in_ptr, float* dst, size_t block_size,
                    size_t height, size_t width, size_t channels,
                    RunMode mode = RunMode::SIMD);

}  // namespace cps
