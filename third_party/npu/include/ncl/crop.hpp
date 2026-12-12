
#pragma once

#include "misc.hpp"
#include "std.hpp"

namespace cps {

// yuv422p format:
// y11 y12 y13 y14
// y21 y22 y23 y24
// y31 y32 y33 y34
// y41 y42 y43 y44
// u11 u12
// u21 u22
// u31 u32
// u41 u42
// v11 v12
// v21 v22
// v31 v32
// v41 v42
void cropYuv422p(const char* src, int in_h, int in_w, char* dst, int out_h,
                 int out_w, int crop_pos_h, int crop_pos_w,
                 RunMode mode = RunMode::SIMD);

// origin big yuv data layout is like:
// image1_line1_Y image2_line1_Y .................. imageN_line1_Y
// image1_line2_Y image2_line2_Y .................. imageN_line2_Y
// ...............................................................
// image1_lineM_Y image2_lineM_Y .................. imageN_lineM_Y
// image1_line1_U ... imageN_line1_U
// image1_line2_U ... imageN_line2_U
// .................................
// image1_lineM_U ... imageN_lineM_U
// image1_line1_V ... imageN_line1_V
// image1_line2_V ... imageN_line2_V
// .................................
// image1_lineM_V ... imageN_lineM_V
void split1Yuv422pFromN(const char* src, int in_h, int in_w, char* dst,
                        int out_h, int out_w, int split_idx, int image_num = 4,
                        RunMode mode = RunMode::SIMD);

// NOTE: very special implementation for an special need, it's not general
void split4Yuv422pFrom4(const char* src, int in_h, int in_w, char* out_ptr0,
                        char* out_ptr1, char* out_ptr2, char* out_ptr3,
                        int out_h, int out_w, RunMode mode = RunMode::SIMD);

void zmcyuvSplit1Yuv422pFromN(const char* src, int in_h, int in_w, char* dst,
                              int out_h, int out_w, int split_idx,
                              int image_num = 4, RunMode mode = RunMode::SIMD);
void zmcyuvSplit1ParamFromN(const char* src, int in_h, int in_w, char* dst,
                            int out_h, int out_w, int split_idx,
                            int image_num = 4, RunMode mode = RunMode::SIMD);
void zmcyuvSplit1Yuv422pFromN(const char* src, int in_h, int in_w,
                              char* out_image_ptr, char* out_param_ptr,
                              int out_h, int out_w, int split_idx,
                              int image_num = 4, RunMode mode = RunMode::SIMD);

void zmcyuvSplit4Yuv422pFrom4(const char* src, int in_h, int in_w,
                              char* out_ptr0, char* out_ptr1, char* out_ptr2,
                              char* out_ptr3, int out_h, int out_w,
                              RunMode mode = RunMode::SIMD);
void zmcyuvSplit4ParamFrom4(const char* src, int in_h, int in_w, char* out_ptr0,
                            char* out_ptr1, char* out_ptr2, char* out_ptr3,
                            int out_h, int out_w, RunMode mode = RunMode::SIMD);
void zmcyuvSplit4Yuv422pFrom4(const char* src, int in_h, int in_w,
                              char* out_image_ptr0, char* out_image_ptr1,
                              char* out_image_ptr2, char* out_image_ptr3,
                              char* out_param_ptr0, char* out_param_ptr1,
                              char* out_param_ptr2, char* out_param_ptr3,
                              int out_h, int out_w,
                              RunMode mode = RunMode::SIMD);

void zmyuvcSplit1Yuv422pFromN(const char* src, int in_h, int in_w, char* dst,
                              int out_h, int out_w, int split_idx,
                              int image_num = 4, RunMode mode = RunMode::SIMD);
void zmyuvcSplit1ParamFromN(const char* src, int in_h, int in_w, char* dst,
                            int out_h, int out_w, int split_idx,
                            int image_num = 4, RunMode mode = RunMode::SIMD);
void zmyuvcSplit1Yuv422pFromN(const char* src, int in_h, int in_w,
                              char* out_image_ptr, char* out_param_ptr,
                              int out_h, int out_w, int split_idx,
                              int image_num = 4, RunMode mode = RunMode::SIMD);

void zmyuvcSplit4Yuv422pFrom4(const char* src, int in_h, int in_w,
                              char* out_ptr0, char* out_ptr1, char* out_ptr2,
                              char* out_ptr3, int out_h, int out_w,
                              RunMode mode = RunMode::SIMD);
void zmyuvcSplit4ParamFrom4(const char* src, int in_h, int in_w, char* out_ptr0,
                            char* out_ptr1, char* out_ptr2, char* out_ptr3,
                            int out_h, int out_w, RunMode mode = RunMode::SIMD);
void zmyuvcSplit4Yuv422pFrom4(const char* src, int in_h, int in_w,
                              char* out_image_ptr0, char* out_image_ptr1,
                              char* out_image_ptr2, char* out_image_ptr3,
                              char* out_param_ptr0, char* out_param_ptr1,
                              char* out_param_ptr2, char* out_param_ptr3,
                              int out_h, int out_w,
                              RunMode mode = RunMode::SIMD);
}  // namespace cps
