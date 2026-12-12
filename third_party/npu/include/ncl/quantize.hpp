
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void quantizeRound(const float* src, int8_t* dst, size_t num, float scale,
                   RunMode mode = RunMode::SIMD);

void quantizeRound(const float* src, uint8_t* dst, size_t num, float scale,
                   RunMode mode = RunMode::SIMD);

void quantizeRound(const float* src, int8_t* dst, size_t num, float scale,
                   int8_t zero_point, RunMode mode = RunMode::SIMD);

void quantizeRound(const float* src, uint8_t* dst, size_t num, float scale,
                   uint8_t zero_point, RunMode mode = RunMode::SIMD);

void quantizeRoundChw(const float* src, int8_t* dst, size_t h, size_t w,
                      size_t c, size_t channel_stride, const float* scale,
                      RunMode mode = RunMode::SIMD);

void quantizeRoundChw(const float* src, uint8_t* dst, size_t h, size_t w,
                      size_t c, size_t channel_stride, const float* scale,
                      RunMode mode = RunMode::SIMD);

void quantizeRoundChw(const float* src, int8_t* dst, size_t h, size_t w,
                      size_t c, size_t channel_stride, const float* scale,
                      const int8_t* zero_point, RunMode mode = RunMode::SIMD);

void quantizeRoundChw(const float* src, uint8_t* dst, size_t h, size_t w,
                      size_t c, size_t channel_stride, const float* scale,
                      const uint8_t* zero_point, RunMode mode = RunMode::SIMD);

void quantizeRoundHwc(const float* src, int8_t* dst, size_t h, size_t w,
                      size_t c, const float* scale,
                      RunMode mode = RunMode::SIMD);

void quantizeRoundHwc(const float* src, uint8_t* dst, size_t h, size_t w,
                      size_t c, const float* scale,
                      RunMode mode = RunMode::SIMD);

void quantizeRoundHwc(const float* src, int8_t* dst, size_t h, size_t w,
                      size_t c, const float* scale, const int8_t* zero_point,
                      RunMode mode = RunMode::SIMD);

void quantizeRoundHwc(const float* src, uint8_t* dst, size_t h, size_t w,
                      size_t c, const float* scale, const uint8_t* zero_point,
                      RunMode mode = RunMode::SIMD);

void quantizeNearest(const float* src, int8_t* dst, size_t num, float scale,
                     RunMode mode = RunMode::SIMD);

void quantizeNearest(const float* src, uint8_t* dst, size_t num, float scale,
                     RunMode mode = RunMode::SIMD);

void quantizeNearest(const float* src, int8_t* dst, size_t num, float scale,
                     int8_t zero_point, RunMode mode = RunMode::SIMD);

void quantizeNearest(const float* src, uint8_t* dst, size_t num, float scale,
                     uint8_t zero_point, RunMode mode = RunMode::SIMD);

void quantizeNearestChw(const float* src, int8_t* dst, size_t h, size_t w,
                        size_t c, size_t channel_stride, const float* scale,
                        RunMode mode = RunMode::SIMD);

void quantizeNearestChw(const float* src, uint8_t* dst, size_t h, size_t w,
                        size_t c, size_t channel_stride, const float* scale,
                        RunMode mode = RunMode::SIMD);

void quantizeNearestChw(const float* src, int8_t* dst, size_t h, size_t w,
                        size_t c, size_t channel_stride, const float* scale,
                        const int8_t* zero_point, RunMode mode = RunMode::SIMD);

void quantizeNearestChw(const float* src, uint8_t* dst, size_t h, size_t w,
                        size_t c, size_t channel_stride, const float* scale,
                        const uint8_t* zero_point,
                        RunMode mode = RunMode::SIMD);

void quantizeNearestHwc(const float* src, int8_t* dst, size_t h, size_t w,
                        size_t c, const float* scale,
                        RunMode mode = RunMode::SIMD);

void quantizeNearestHwc(const float* src, uint8_t* dst, size_t h, size_t w,
                        size_t c, const float* scale,
                        RunMode mode = RunMode::SIMD);

void quantizeNearestHwc(const float* src, int8_t* dst, size_t h, size_t w,
                        size_t c, const float* scale, const int8_t* zero_point,
                        RunMode mode = RunMode::SIMD);

void quantizeNearestHwc(const float* src, uint8_t* dst, size_t h, size_t w,
                        size_t c, const float* scale, const uint8_t* zero_point,
                        RunMode mode = RunMode::SIMD);

void quantizeNearest(const float16* src, int8_t* dst, size_t num, float16 scale,
                     RunMode mode = RunMode::SIMD);

void quantizeNearest(const float16* src, uint8_t* dst, size_t num,
                     float16 scale, RunMode mode = RunMode::SIMD);

void quantizeNearestHwc(const float16* src, int8_t* dst, size_t h, size_t w,
                        size_t c, const float16* scale,
                        RunMode mode = RunMode::SIMD);

void quantizeNearestHwc(const float16* src, uint8_t* dst, size_t h, size_t w,
                        size_t c, const float16* scale,
                        RunMode mode = RunMode::SIMD);

}  // namespace cps
