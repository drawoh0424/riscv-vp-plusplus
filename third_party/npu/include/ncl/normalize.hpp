
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

/** @brief normalizePacked
Normalize the Packed data.
eg: RLRLRLRL, RGBRGBRGBRGB, RGBARGBARGBARGBA

@param src Input data address.
@param dst Output data address.
@param num Total number of data.
@param mean Address of mean array.
@param var Address of variance array.
@param channel Mean variance array length.
@param mode Operating mode

@return void
@note   Mean and variance arrays have the same length.
eg: RGBRGBRGBRGB
num : 12
channel : 3
(R - mean_r)/var_r
(R - mean_g)/var_g
(R - mean_b)/var_b
*/
void normalizePacked(const uint8_t* src, float* dst, size_t num,
                     const float* mean, const float* var, size_t channel,
                     RunMode mode = RunMode::SIMD);

void normalizePacked(const int8_t* src, float* dst, size_t num,
                     const float* mean, const float* var, size_t channel,
                     RunMode mode = RunMode::SIMD);

void normalizePacked(const float* src, float* dst, size_t num,
                     const float* mean, const float* var, size_t channel,
                     RunMode mode = RunMode::SIMD);

/** @brief normalizePlanar
Normalize the Planar data.
eg: LLLLLRRRRR, RRRRGGGGBBBB, RRRRGGGGBBBBAAAA

@param src Input data address.
@param dst Output data address.
@param num Total number of data.
@param mean Address of mean array.
@param var Address of variance array.
@param channel Mean variance array length.
@param mode Operating mode

@return void
@note   Mean and variance arrays have the same length.
eg: RRRRGGGGBBBB
num : 12
channel : 3
(R - mean_r)/var_r
(R - mean_g)/var_g
(R - mean_b)/var_b
*/
void normalizePlanar(const uint8_t* src, float* dst, size_t num,
                     const float* mean, const float* var, size_t channel,
                     RunMode mode = RunMode::SIMD);

void normalizePlanar(const int8_t* src, float* dst, size_t num,
                     const float* mean, const float* var, size_t channel,
                     RunMode mode = RunMode::SIMD);

void normalizePlanar(const float* src, float* dst, size_t num,
                     const float* mean, const float* var, size_t channel,
                     RunMode mode = RunMode::SIMD);

void calcMeanRsd(const float* src, int num, int stride, float epsilon,
                 float& mean, float& rsd, RunMode mode = RunMode::SIMD);

// mean and rsd num equal to stride
void calcMeanRsd(const float* src, int num, int stride, float epsilon,
                 float* mean, float* rsd, RunMode mode = RunMode::SIMD);

// mean and rsd num equal to group, (stride % group) == 0
void calcMeanRsd(const float* src, int num, int stride, int group,
                 float epsilon, float* mean, float* rsd,
                 RunMode mode = RunMode::SIMD);

void calcMeanRsd(const float16* src, int num, int stride, float16 epsilon,
                 float16& mean, float16& rsd, RunMode mode = RunMode::SIMD);

// mean and rsd num equal to stride
void calcMeanRsd(const float16* src, int num, int stride, float16 epsilon,
                 float16* mean, float16* rsd, RunMode mode = RunMode::SIMD);

// mean and rsd num equal to group, (stride % group) == 0
void calcMeanRsd(const float16* src, int num, int stride, int group,
                 float16 epsilon, float16* mean, float16* rsd,
                 RunMode mode = RunMode::SIMD);

}  // namespace cps
