
#pragma once
#include "misc.hpp"
#include "std.hpp"

namespace cps {

void pixelShuffleChw(const int8_t* src, int8_t* dst, size_t in_c, size_t in_h,
                     size_t in_w, size_t upscale_factor,
                     RunMode mode = RunMode::SIMD);

void pixelShuffleChw(const uint8_t* src, uint8_t* dst, size_t in_c, size_t in_h,
                     size_t in_w, size_t upscale_factor,
                     RunMode mode = RunMode::SIMD);

void pixelShuffleHwc(const int8_t* src, int8_t* dst, size_t in_c, size_t in_h,
                     size_t in_w, size_t upscale_factor,
                     RunMode mode = RunMode::SIMD);

void pixelShuffleHwc(const uint8_t* src, uint8_t* dst, size_t in_c, size_t in_h,
                     size_t in_w, size_t upscale_factor,
                     RunMode mode = RunMode::SIMD);
}  // namespace cps
