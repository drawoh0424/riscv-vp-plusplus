#pragma once

#include "misc.hpp"
#include "shape.hpp"

namespace cps {

struct BroadcastReport {
  BroadcastReport(int ndim);
  BroadcastReport(int status, const vector<int>& value);
  // <0: can not broadcast
  // 0: no need to broadcast, dimension is the same
  // >0: can broadcast
  int broadcast_status;

  // if need broadcast, this flag indicates:
  // if 1x1x3->3x3x3, this flag is non-zero
  // if 3x1x3->3x3x3, this flag is zero
  int broadcast_only_high_dim;

  // 1. vector size is dimension number
  // 2. vector contents: 0 is not broadcast, non-0 is broadcast dimension value
  vector<int> broadcast_value;

  // given a normal coord, transform to broadcast data's coord
  vector<int> transCoord(const vector<int>& normal_coord);
  vector<int64_t> transCoord(const vector<int64_t>& normal_coord);
};

unique_ptr<BroadcastReport> checkBroadcast(const int* src_shape, int in_dim,
                                           const int* dst_shape, int out_dim);

// if src dims is 3x3, dst_ndim is 4, dimension will be expanded to 1x1x3x3
vector<int> expandDims(const int* src_dims, int src_ndim, int dst_ndim);
void expandDims(const int* src_dims, int src_ndim, int* dst_dims, int dst_ndim);

// NOTE that broadcast is not sensitive for data type, so:
// 1. if sizeof(T) is 1, use int8_t version
// 2. if sizeof(T) is 2, use int16_t version
// 3. if sizeof(T) is 4, use int32_t version
// 4. if sizeof(T) is 8, use int64_t version
// and also, broadcast haven't simd implementation
void broadcast(int ndim, const int8_t* src, const int* src_shape, int8_t* dst,
               const int* dst_shape);

void broadcast(int ndim, const int16_t* src, const int* src_shape, int16_t* dst,
               const int* dst_shape);

void broadcast(int ndim, const int32_t* src, const int* src_shape, int32_t* dst,
               const int* dst_shape);

void broadcast(int ndim, const int64_t* src, const int* src_shape, int64_t* dst,
               const int* dst_shape);

// have both src ndim and dst ndim APIs:
void broadcast(const int8_t* src, const int* src_shape, int src_ndim,
               int8_t* dst, const int* dst_shape, int dst_ndim);
void broadcast(const int16_t* src, const int* src_shape, int src_ndim,
               int16_t* dst, const int* dst_shape, int dst_ndim);
void broadcast(const int32_t* src, const int* src_shape, int src_ndim,
               int32_t* dst, const int* dst_shape, int dst_ndim);
void broadcast(const int64_t* src, const int* src_shape, int src_ndim,
               int64_t* dst, const int* dst_shape, int dst_ndim);

}  // namespace cps
