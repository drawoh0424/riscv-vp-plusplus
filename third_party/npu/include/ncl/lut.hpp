#pragma once

#include "std.hpp"

namespace cps {

void lut(const uint8_t* src, int8_t* dst, int64_t num, const int8_t* table,
         RunMode mode = RunMode::SIMD);

void lut(const uint8_t* src, uint8_t* dst, int64_t num, const uint8_t* table,
         RunMode mode = RunMode::SIMD);

void lut(const uint8_t* src, float* dst, int64_t num, const float* table,
         RunMode mode = RunMode::SIMD);

void lut(const uint8_t* src, int8_t* dst, const int* dims, int ndim, int axis,
         const int8_t* table, RunMode mode = RunMode::SIMD);

void lut(const uint8_t* src, uint8_t* dst, const int* dims, int ndim, int axis,
         const uint8_t* table, RunMode mode = RunMode::SIMD);

void lut(const uint8_t* src, float* dst, const int* dims, int ndim, int axis,
         const float* table, RunMode mode = RunMode::SIMD);

}  // namespace cps
