
#pragma once

#include "misc.hpp"

namespace cps {

enum class PadMode { constant, reflect, edge };

void padHwc(const float* src, float* dst, int h, int w, int c, int pl, int pt,
            int pr, int pb, PadMode pad_mode = PadMode::constant,
            float constant_value = 0.f, RunMode mode = RunMode::SIMD);

void padHwc(const int8_t* src, int8_t* dst, int h, int w, int c, int pl, int pt,
            int pr, int pb, PadMode pad_mode = PadMode::constant,
            int8_t constant_value = 0, RunMode mode = RunMode::SIMD);

void padHwc(const uint8_t* src, uint8_t* dst, int h, int w, int c, int pl,
            int pt, int pr, int pb, PadMode pad_mode = PadMode::constant,
            uint8_t constant_value = 0, RunMode mode = RunMode::SIMD);

void padHwcZero(const float* src, float* dst, int h, int w, int c, int pl,
                int pt, int pr, int pb, RunMode mode = RunMode::SIMD);

void padHwcZero(const int8_t* src, int8_t* dst, int h, int w, int c, int pl,
                int pt, int pr, int pb, RunMode mode = RunMode::SIMD);

void padHwcZero(const uint8_t* src, uint8_t* dst, int h, int w, int c, int pl,
                int pt, int pr, int pb, RunMode mode = RunMode::SIMD);

}  // namespace cps
