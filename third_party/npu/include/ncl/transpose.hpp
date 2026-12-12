
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

// 2-dimensional mathematical transpose

void transpose2d(const uint8_t* src, uint8_t* dst, size_t h, size_t w,
                 RunMode mode = RunMode::SIMD);

void transpose2d(const uint16_t* src, uint16_t* dst, size_t h, size_t w,
                 RunMode mode = RunMode::SIMD);

void transpose2d(const uint32_t* src, uint32_t* dst, size_t h, size_t w,
                 RunMode mode = RunMode::SIMD);

void transpose2d(const uint64_t* src, uint64_t* dst, size_t h, size_t w,
                 RunMode mode = RunMode::SIMD);

void transpose2d(const uint8_t* src, uint8_t* dst, size_t h, size_t w,
                 size_t in_stride, size_t out_stride,
                 RunMode mode = RunMode::SIMD);

void transpose2d(const uint16_t* src, uint16_t* dst, size_t h, size_t w,
                 size_t in_stride, size_t out_stride,
                 RunMode mode = RunMode::SIMD);

void transpose2d(const uint32_t* src, uint32_t* dst, size_t h, size_t w,
                 size_t in_stride, size_t out_stride,
                 RunMode mode = RunMode::SIMD);

void transpose2d(const uint64_t* src, uint64_t* dst, size_t h, size_t w,
                 size_t in_stride, size_t out_stride,
                 RunMode mode = RunMode::SIMD);

// Align onnx's transpose, align pytorch's permute
// onnx:    https://github.com/onnx/onnx/blob/main/docs/Operators.md#Transpose
// pytorch:
// https://pytorch.org/docs/stable/generated/torch.permute.html?highlight=permute#torch.permute

void transpose(const uint8_t* src, uint8_t* dst, const size_t* in_dims,
               size_t num_dims, const size_t* perm,
               RunMode mode = RunMode::SIMD);

void transpose(const uint16_t* src, uint16_t* dst, const size_t* in_dims,
               size_t num_dims, const size_t* perm,
               RunMode mode = RunMode::SIMD);

void transpose(const uint32_t* src, uint32_t* dst, const size_t* in_dims,
               size_t num_dims, const size_t* perm,
               RunMode mode = RunMode::SIMD);

void transpose(const uint64_t* src, uint64_t* dst, const size_t* in_dims,
               size_t num_dims, const size_t* perm,
               RunMode mode = RunMode::SIMD);

/** @brief chw2hwc
Transform data layout
eg: RRRRLLLL => RLRLRLRL,
    RRRRGGGGBBBB => RGBRGBRGBRGB,
@param src Input data address.
@param dst Output data address.
@param h H channel value.
@param w W channel value.
@param c C channel value.
@param channel_stride Stride for C channel.
@param mode Operating mode

@return void
@note   hwc data layout, memory is contiguous
        chw data layout, support padding between c channels
eg:
RRR0LLL0 => RLRLRL
channel_stride : 4
h * w          : 3
*/

void chw2hwc(const uint8_t* src, uint8_t* dst, size_t h, size_t w, size_t c,
             size_t channel_stride, RunMode mode = RunMode::SIMD);

void chw2hwc(const uint16_t* src, uint16_t* dst, size_t h, size_t w, size_t c,
             size_t channel_stride, RunMode mode = RunMode::SIMD);

void chw2hwc(const uint32_t* src, uint32_t* dst, size_t h, size_t w, size_t c,
             size_t channel_stride, RunMode mode = RunMode::SIMD);

void chw2hwc(const uint64_t* src, uint64_t* dst, size_t h, size_t w, size_t c,
             size_t channel_stride, RunMode mode = RunMode::SIMD);

/** @brief hwc2chw
Transform data layout
eg: RLRLRLRL => RRRRLLLL,
    RGBRGBRGBRGB => RRRRGGGGBBBB,
@param src Input data address.
@param dst Output data address.
@param h H channel value.
@param w W channel value.
@param c C channel value.
@param channel_stride Stride for C channel.
@param mode Operating mode

@return void
@note   hwc data layout, memory is contiguous
        chw data layout, support padding between c channels
eg:
RLRLRL => RRR*LLL*
channel_stride : 4
h * w          : 3
*/

void hwc2chw(const uint8_t* src, uint8_t* dst, size_t h, size_t w, size_t c,
             size_t out_channel_stride, RunMode mode = RunMode::SIMD);

void hwc2chw(const uint16_t* src, uint16_t* dst, size_t h, size_t w, size_t c,
             size_t out_channel_stride, RunMode mode = RunMode::SIMD);

void hwc2chw(const uint32_t* src, uint32_t* dst, size_t h, size_t w, size_t c,
             size_t out_channel_stride, RunMode mode = RunMode::SIMD);

void hwc2chw(const uint64_t* src, uint64_t* dst, size_t h, size_t w, size_t c,
             size_t channel_stride, RunMode mode = RunMode::SIMD);

}  // namespace cps
