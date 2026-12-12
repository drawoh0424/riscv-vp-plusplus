
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

// clang-format off
// gemm definition: Y = alpha * A * B + beta * C
// a: a_dim0 x a_dim1, support broadcast
// b: b_dim0 x b_dim1, support broadcast
// c: have following situations
// 1. transpose_a = false, transpose_b = false, at this time dot product axis is a_dim1 and b_dim0, output is a_dim0 x b_dim1, 
//    Equivalent to: (a_dim0, a_dim1) * (b_dim0, b_dim1) = (a_dim0, b_dim1)
// 2. transpose_a = false, transpose_b = true, at this time dot product axis is a_dim1 and b_dim1, output is a_dim0 x b_dim0
//    Equivalent to: (a_dim0, a_dim1) * (b_dim1, b_dim0) = (a_dim0, b_dim0)
// 3. transpose_a = true, transpose_b = false, at this time dot product axis is a_dim0 and b_dim0, output is a_dim1 x b_dim1
//    Equivalent to: (a_dim1, a_dim0) * (b_dim0, b_dim1) = (a_dim1, b_dim1)
// 4. transpose_a = true, transpose_b = true, at this time dot product axis is a_dim0 and b_dim1, output is a_dim1 x b_dim0
//    Equivalent to: (a_dim1, a_dim0) * (b_dim1, b_dim0) = (a_dim1, b_dim0)
// bias: bias pointer, support broadcast, bias_num is bias size
// clang-format on

// no alpha, no c
void gemm(const float *a, int a_dim0, int a_dim1, bool transpose_a,
          const float *b, int b_dim0, int b_dim1, bool transpose_b, float *y,
          RunMode mode = RunMode::SIMD);

// with alpha, no c
void gemm(const float *a, int a_dim0, int a_dim1, bool transpose_a,
          const float *b, int b_dim0, int b_dim1, bool transpose_b, float alpha,
          float *y, RunMode mode = RunMode::SIMD);

// with c, no alpha, no beta
void gemm(const float *a, int a_dim0, int a_dim1, bool transpose_a,
          const float *b, int b_dim0, int b_dim1, bool transpose_b, float *c,
          int c_dim0, int c_dim1, float *y, RunMode mode = RunMode::SIMD);

// with c, with alpha, with beta
void gemm(const float *a, int a_dim0, int a_dim1, bool transpose_a,
          const float *b, int b_dim0, int b_dim1, bool transpose_b, float *c,
          int c_dim0, int c_dim1, float alpha, float beta, float *y,
          RunMode mode = RunMode::SIMD);

// Auxiliary function, when doing matrix multipication, output shape is MxN, and
// multiply axis is K
void findMNK(int a_dim0, int a_dim1, bool transpose_a, int b_dim0, int b_dim1,
             bool transpose_b, int &M, int &N, int &K);

}  // namespace cps
