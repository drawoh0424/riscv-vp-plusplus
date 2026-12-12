#pragma once

#include "std.hpp"

namespace cps {

enum class CoordTransforMode {
  half_pixel,
  half_pixel_symmetric,
  pytorch_half_pixel,
  align_corners,
  asymmetric,
  tf_crop_and_resize
};

enum class ResizeMode { nearest, bilinear, bicubic };

enum class NearestMode { round_prefer_floor, round_prefer_ceil, floor, ceil };

void resize(const uint8_t* src, int src_h, int src_w, int src_c, uint8_t* dst,
            int dst_h, int dst_w, ResizeMode resize_mode = ResizeMode::nearest,
            NearestMode nearest_mode = NearestMode::round_prefer_floor,
            RunMode mode = RunMode::SIMD);

void resize(const float16* src, int src_h, int src_w, int src_c, float16* dst,
            int dst_h, int dst_w, ResizeMode resize_mode = ResizeMode::nearest,
            NearestMode nearest_mode = NearestMode::round_prefer_floor,
            RunMode mode = RunMode::SIMD);

void resize(const float* src, int src_h, int src_w, int src_c, float* dst,
            int dst_h, int dst_w, ResizeMode resize_mode = ResizeMode::nearest,
            NearestMode nearest_mode = NearestMode::round_prefer_floor,
            RunMode mode = RunMode::SIMD);
}  // namespace cps
