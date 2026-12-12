
#pragma once

#include "std.hpp"

namespace cps {

int8_t clipToInt8(int64_t value);
int8_t clipToInt8(int32_t value);
int8_t clipToInt8(int16_t value);
int8_t clipToInt8(float value);

uint8_t clipToUint8(int64_t value);
uint8_t clipToUint8(int32_t value);
uint8_t clipToUint8(int16_t value);
uint8_t clipToUint8(float value);

unsigned short fp32ToFp16(float value);
float fp16ToFp32(unsigned short value);
unsigned short fp32ToBf16(float value);
float bf16ToFp32(unsigned short value);

void cvtFloatToHalf(const float *src, float16 *dst, size_t num,
                    RunMode mode = RunMode::SIMD);
void cvtHalfToFloat(const float16 *src, float *dst, size_t num,
                    RunMode mode = RunMode::SIMD);

}  // namespace cps
