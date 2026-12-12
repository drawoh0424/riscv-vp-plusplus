
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

void layernorm(const float *src, float *dst, int num, const float *gamma,
               const float *beta, int reduce_num, float epsilon,
               RunMode mode = RunMode::SIMD);

void layernorm(const float16 *src, float16 *dst, int num, const float16 *gamma,
               const float16 *beta, int reduce_num, float16 epsilon,
               RunMode mode = RunMode::SIMD);

}  // namespace cps
