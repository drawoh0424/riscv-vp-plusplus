
#pragma once
#include "misc.hpp"
#include "std.hpp"

namespace cps {

// yuv422p format:
// y11 y12 y13 y14
// u11 u12
// v11 v12

// RGB format:
// RGBRGB
// BGR format:
// BGRBGR

void yuv422p2Rgb(const uint8_t* src_y, const uint8_t* src_u,
                 const uint8_t* src_v, size_t y_stride, size_t uv_stride,
                 uint8_t* dst_rgb, size_t h, size_t w, size_t rgb_w_stride,
                 RunMode mode = RunMode::SIMD);

void yuv422p2Bgr(const uint8_t* src_y, const uint8_t* src_u,
                 const uint8_t* src_v, size_t y_stride, size_t uv_stride,
                 uint8_t* dst_rgb, size_t h, size_t w, size_t rgb_w_stride,
                 RunMode mode = RunMode::SIMD);

// yuyv format:
// y0 u0 y1 v0 y2 u1 y3 v1
void yuyv2Rgb(const uint8_t* src, size_t src_stride, uint8_t* dst,
              size_t dst_stride, size_t h, size_t w,
              RunMode mode = RunMode::SIMD);

void yuyv2Bgr(const uint8_t* src, size_t src_stride, uint8_t* dst,
              size_t dst_stride, size_t h, size_t w,
              RunMode mode = RunMode::SIMD);

void yuv422pToUYVYRow(const uint8_t* src_y, const uint8_t* src_u,
                      const uint8_t* src_v, uint8_t* dst_uyvy, size_t width,
                      RunMode mode = RunMode::SIMD);

void yuyvTo422p(const uint8_t* src, uint8_t* dst_y, uint8_t* dst_u,
                uint8_t* dst_v, size_t width, size_t height,
                RunMode mode = RunMode::SIMD);

// 2*w yuyv format:
// y0 u0 y1 v0 y2 u1 y3 v1, y0 u0 y1 v0 y2 u1 y3 v1
// ...
// dst_y0: y0 y1 y3 y4 ...
// ...
// dst_y1: yn yn+1 yn+2 yn+3 ...
// ...
void split2YuyvToYuv422pFrom2(const uint8_t* src, uint8_t* dst_y0,
                              uint8_t* dst_u0, uint8_t* dst_v0, uint8_t* dst_y1,
                              uint8_t* dst_u1, uint8_t* dst_v1, size_t width,
                              size_t height, RunMode mode = RunMode::SIMD);

// 2*w yuyv format:
// y0 u0 y1 v0 y2 u1 y3 v1, y0 u0 y1 v0 y2 u1 y3 v1
// ...
// dst_0: rgb0 rbg1 rgb2 rgb3
// ...
// dst_1: rgb0 rbg1 rgb2 rgb3
// ...
void split2Yuyv2RgbFrom2(const uint8_t* src, size_t src_stride, uint8_t* dst_0,
                         uint8_t* dst_1, size_t dst_stride, size_t in_h,
                         size_t in_w, RunMode mode = RunMode::SIMD);

void split2Yuyv2BgrFrom2(const uint8_t* src, size_t src_stride, uint8_t* dst_0,
                         uint8_t* dst_1, size_t dst_stride, size_t in_h,
                         size_t in_w, RunMode mode = RunMode::SIMD);

void zmSplit1Yuv422p2RgbFromN(const uint8_t* src_y, const uint8_t* src_u,
                              const uint8_t* src_v, size_t in_w,
                              uint8_t* out_ptr, size_t out_h, size_t out_w,
                              size_t split_idx, size_t image_num = 4,
                              RunMode mode = RunMode::SIMD);

void zmSplit1Yuv422p2BgrFromN(const uint8_t* src_y, const uint8_t* src_u,
                              const uint8_t* src_v, size_t in_w,
                              uint8_t* out_ptr, size_t out_h, size_t out_w,
                              size_t split_idx, size_t image_num = 4,
                              RunMode mode = RunMode::SIMD);

void zmColumnSplit4Yuv422p2RgbFrom4(const uint8_t* src_y, const uint8_t* src_u,
                                    const uint8_t* src_v, size_t in_w,
                                    uint8_t* out_ptr0, uint8_t* out_ptr1,
                                    uint8_t* out_ptr2, uint8_t* out_ptr3,
                                    size_t out_h, size_t out_w,
                                    RunMode mode = RunMode::SIMD);

void zmColumnSplit4Yuv422p2BgrFrom4(const uint8_t* src_y, const uint8_t* src_u,
                                    const uint8_t* src_v, size_t in_w,
                                    uint8_t* out_ptr0, uint8_t* out_ptr1,
                                    uint8_t* out_ptr2, uint8_t* out_ptr3,
                                    size_t out_h, size_t out_w,
                                    RunMode mode = RunMode::SIMD);

void zmRowSplit4Yuv422p2RgbFrom4(const uint8_t* src_y, const uint8_t* src_u,
                                 const uint8_t* src_v, size_t in_w,
                                 uint8_t* out_ptr0, uint8_t* out_ptr1,
                                 uint8_t* out_ptr2, uint8_t* out_ptr3,
                                 size_t out_h, size_t out_w,
                                 RunMode mode = RunMode::SIMD);

void zmRowSplit4Yuv422p2BgrFrom4(const uint8_t* src_y, const uint8_t* src_u,
                                 const uint8_t* src_v, size_t in_w,
                                 uint8_t* out_ptr0, uint8_t* out_ptr1,
                                 uint8_t* out_ptr2, uint8_t* out_ptr3,
                                 size_t out_h, size_t out_w,
                                 RunMode mode = RunMode::SIMD);

void zmSplit1Yuv422pToUYVYRowFromN(const uint8_t* src_y, const uint8_t* src_u,
                                   const uint8_t* src_v, size_t in_w,
                                   uint8_t* dst_uyvy, size_t out_w,
                                   size_t split_idx, size_t image_num,
                                   RunMode mode = RunMode::SIMD);

void zmSplit4Yuv422pToUYVYRowFrom4(const uint8_t* src_y, const uint8_t* src_u,
                                   const uint8_t* src_v, size_t in_w,
                                   uint8_t* out_ptr0, uint8_t* out_ptr1,
                                   uint8_t* out_ptr2, uint8_t* out_ptr3,
                                   size_t out_w, RunMode mode = RunMode::SIMD);

void zmcyuvColumnSplit4Yuv422p2RgbAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);

void zmcyuvColumnSplit4Yuv422p2BgrAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);

void zmcyuvRowSplit4Yuv422p2RgbAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);

void zmcyuvRowSplit4Yuv422p2BgrAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);

void zmyuvcColumnSplit4Yuv422p2RgbAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);

void zmyuvcColumnSplit4Yuv422p2BgrAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);

void zmyuvcRowSplit4Yuv422p2RgbAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);

void zmyuvcRowSplit4Yuv422p2BgrAnd2UYVYFrom4(
    const uint8_t* in_ptr, size_t in_h, size_t in_w, uint8_t* rgb_ptr0,
    uint8_t* rgb_ptr1, uint8_t* rgb_ptr2, uint8_t* rgb_ptr3, uint8_t* uyvy_ptr0,
    uint8_t* uyvy_ptr1, uint8_t* uyvy_ptr2, uint8_t* uyvy_ptr3, size_t out_h,
    size_t out_w, RunMode mode = RunMode::SIMD);
}  // namespace cps