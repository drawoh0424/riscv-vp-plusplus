
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void dequantize(const int8_t* src, float* dst, size_t num, float scale,
                RunMode mode = RunMode::SIMD);

void dequantize(const uint8_t* src, float* dst, size_t num, float scale,
                RunMode mode = RunMode::SIMD);

void dequantize(const int8_t* src, float* dst, size_t num, float scale,
                int8_t zero_point, RunMode mode = RunMode::SIMD);

void dequantize(const uint8_t* src, float* dst, size_t num, float scale,
                uint8_t zero_point, RunMode mode = RunMode::SIMD);

void dequantizeChw(const int8_t* src, float* dst, size_t h, size_t w, size_t c,
                   size_t channel_stride, const float* scale,
                   RunMode mode = RunMode::SIMD);

void dequantizeChw(const uint8_t* src, float* dst, size_t h, size_t w, size_t c,
                   size_t channel_stride, const float* scale,
                   RunMode mode = RunMode::SIMD);

void dequantizeChw(const int8_t* src, float* dst, size_t h, size_t w, size_t c,
                   size_t channel_stride, const float* scale,
                   const int8_t* zero_point, RunMode mode = RunMode::SIMD);

void dequantizeChw(const uint8_t* src, float* dst, size_t h, size_t w, size_t c,
                   size_t channel_stride, const float* scale,
                   const uint8_t* zero_point, RunMode mode = RunMode::SIMD);

void dequantizeHwc(const int8_t* src, float* dst, size_t h, size_t w, size_t c,
                   const float* scale, RunMode mode = RunMode::SIMD);

void dequantizeHwc(const uint8_t* src, float* dst, size_t h, size_t w, size_t c,
                   const float* scale, RunMode mode = RunMode::SIMD);

void dequantizeHwc(const int8_t* src, float* dst, size_t h, size_t w, size_t c,
                   const float* scale, const int8_t* zero_point,
                   RunMode mode = RunMode::SIMD);

void dequantizeHwc(const uint8_t* src, float* dst, size_t h, size_t w, size_t c,
                   const float* scale, const uint8_t* zero_point,
                   RunMode mode = RunMode::SIMD);

void dequantize(const int8_t* src, float16* dst, size_t num, float16 scale,
                RunMode mode = RunMode::SIMD);

void dequantize(const uint8_t* src, float16* dst, size_t num, float16 scale,
                RunMode mode = RunMode::SIMD);

void dequantizeHwc(const int8_t* src, float16* dst, size_t h, size_t w,
                   size_t c, const float16* scale,
                   RunMode mode = RunMode::SIMD);

void dequantizeHwc(const uint8_t* src, float16* dst, size_t h, size_t w,
                   size_t c, const float16* scale,
                   RunMode mode = RunMode::SIMD);

}  // namespace cps
