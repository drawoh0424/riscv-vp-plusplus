
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

/** @brief div255NormalizePacked
Divide by 255 then normalize the Packed data.
eg: RLRLRLRL, RGBRGBRGBRGB, RGBARGBARGBARGBA

@param src Input data address.
@param dst Output data address.
@param num Total number of data.
@param mean Address of mean array.
@param var Address of variance array.
@param channel_num Mean variance array length.
@param mode Operating mode

@return void
@note   Mean and variance arrays have the same length.
eg: RGBRGBRGBRGB
num : 12
channel_num : 3
(R / 255 - mean_r)/var_r
(R / 255 - mean_g)/var_g
(R / 255 - mean_b)/var_b
*/

void div255NormalizePacked(const uint8_t* src, float* dst, size_t num,
                           const float* mean, const float* var,
                           size_t channel_num, RunMode mode = RunMode::SIMD);

void div255NormalizePacked(const int8_t* src, float* dst, size_t num,
                           const float* mean, const float* var,
                           size_t channel_num, RunMode mode = RunMode::SIMD);

void div255NormalizePacked(const float* src, float* dst, size_t num,
                           const float* mean, const float* var,
                           size_t channel_num, RunMode mode = RunMode::SIMD);

/** @brief div255NormalizePlanar
Divide by 255 then normalize the Packed data.
eg: LLLLLRRRRR, RRRRGGGGBBBB, RRRRGGGGBBBBAAAA

@param src Input data address.
@param dst Output data address.
@param num Total number of data.
@param mean Address of mean array.
@param var Address of variance array.
@param channel_num Mean variance array length.
@param mode Operating mode

@return void
@note   Mean and variance arrays have the same length.
eg: RRRRGGGGBBBB
num : 12
channel_num : 3
(R / 255 - mean_r)/var_r
(R / 255 - mean_g)/var_g
(R / 255 - mean_b)/var_b
*/

void div255NormalizePlanar(const uint8_t* src, float* dst, size_t num,
                           const float* mean, const float* var,
                           size_t channel_num, RunMode mode = RunMode::SIMD);

void div255NormalizePlanar(const int8_t* src, float* dst, size_t num,
                           const float* mean, const float* var,
                           size_t channel_num, RunMode mode = RunMode::SIMD);

void div255NormalizePlanar(const float* src, float* dst, size_t num,
                           const float* mean, const float* var,
                           size_t channel_num, RunMode mode = RunMode::SIMD);

}  // namespace cps
