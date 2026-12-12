
#pragma once

#include "std.hpp"

namespace cps {

void averagePoolHwc(const float* src, float* dst, int ih, int iw, int ic,
                    int kh, int kw, int sh, int sw, int pl, int pt, int pr,
                    int pb, int64_t out_size, int count_include_pad,
                    RunMode mode = RunMode::SIMD);

void averagePoolHwc(const float16* src, float16* dst, int ih, int iw, int ic,
                    int kh, int kw, int sh, int sw, int pl, int pt, int pr,
                    int pb, int64_t out_size, int count_include_pad,
                    RunMode mode = RunMode::SIMD);
}  // namespace cps
