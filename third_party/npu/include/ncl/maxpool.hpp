
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void maxPoolHwc(const int8_t* src, int ih, int iw, int ic, int kh, int kw,
                int sh, int sw, int pl, int pt, int pr, int pb, int8_t* dst,
                size_t out_size, RunMode mode = RunMode::SIMD);

void maxPoolHwc(const uint8_t* src, int ih, int iw, int ic, int kh, int kw,
                int sh, int sw, int pl, int pt, int pr, int pb, uint8_t* dst,
                size_t out_size, RunMode mode = RunMode::SIMD);

void maxPoolHwc(const float* src, int ih, int iw, int ic, int kh, int kw,
                int sh, int sw, int pl, int pt, int pr, int pb, float* dst,
                size_t out_size, RunMode mode = RunMode::SIMD);
}  // namespace cps
