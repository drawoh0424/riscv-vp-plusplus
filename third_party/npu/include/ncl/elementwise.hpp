#pragma once

#include "std.hpp"

namespace cps {

void add(const float *src1, const int *src1_dims, int src1_ndim,
         const float *src2, const int *src2_dims, int src2_ndim, float *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void sub(const float *src1, const int *src1_dims, int src1_ndim,
         const float *src2, const int *src2_dims, int src2_ndim, float *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void mul(const float *src1, const int *src1_dims, int src1_ndim,
         const float *src2, const int *src2_dims, int src2_ndim, float *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void div(const float *src1, const int *src1_dims, int src1_ndim,
         const float *src2, const int *src2_dims, int src2_ndim, float *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void max(const float *src1, const int *src1_dims, int src1_ndim,
         const float *src2, const int *src2_dims, int src2_ndim, float *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void min(const float *src1, const int *src1_dims, int src1_ndim,
         const float *src2, const int *src2_dims, int src2_ndim, float *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void pow(const float *src1, const int *src1_dims, int src1_ndim,
         const float *src2, const int *src2_dims, int src2_ndim, float *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void add(const float16 *src1, const int *src1_dims, int src1_ndim,
         const float16 *src2, const int *src2_dims, int src2_ndim, float16 *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void sub(const float16 *src1, const int *src1_dims, int src1_ndim,
         const float16 *src2, const int *src2_dims, int src2_ndim, float16 *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void mul(const float16 *src1, const int *src1_dims, int src1_ndim,
         const float16 *src2, const int *src2_dims, int src2_ndim, float16 *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void div(const float16 *src1, const int *src1_dims, int src1_ndim,
         const float16 *src2, const int *src2_dims, int src2_ndim, float16 *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void max(const float16 *src1, const int *src1_dims, int src1_ndim,
         const float16 *src2, const int *src2_dims, int src2_ndim, float16 *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void min(const float16 *src1, const int *src1_dims, int src1_ndim,
         const float16 *src2, const int *src2_dims, int src2_ndim, float16 *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);

void pow(const float16 *src1, const int *src1_dims, int src1_ndim,
         const float16 *src2, const int *src2_dims, int src2_ndim, float16 *dst,
         const int *dst_dims, int dst_ndim, RunMode mode = RunMode::SIMD);
}  // namespace cps
