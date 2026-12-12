
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void div255(const int8_t* src, float* dst, size_t num,
            RunMode mode = RunMode::SIMD);
void div255(const uint8_t* src, float* dst, size_t num,
            RunMode mode = RunMode::SIMD);
void div255(const int32_t* src, float* dst, size_t num,
            RunMode mode = RunMode::SIMD);
void div255(const uint32_t* src, float* dst, size_t num,
            RunMode mode = RunMode::SIMD);
void div255(const float* src, float* dst, size_t num,
            RunMode mode = RunMode::SIMD);

}  // namespace cps
