
#pragma once

#include "misc.hpp"

namespace cps {

// general topk
void topk(const int8_t* in_ptr, size_t num, size_t topk, int8_t* values,
          size_t* indices, bool largest = true, RunMode mode = RunMode::Naive);

void topk(const uint8_t* in_ptr, size_t num, size_t topk, uint8_t* values,
          size_t* indices, bool largest = true, RunMode mode = RunMode::Naive);

void topk(const int16_t* in_ptr, size_t num, size_t topk, int16_t* values,
          size_t* indices, bool largest = true, RunMode mode = RunMode::Naive);

void topk(const uint16_t* in_ptr, size_t num, size_t topk, uint16_t* values,
          size_t* indices, bool largest = true, RunMode mode = RunMode::Naive);

void topk(const int32_t* in_ptr, size_t num, size_t topk, int32_t* values,
          size_t* indices, bool largest = true, RunMode mode = RunMode::Naive);

void topk(const uint32_t* in_ptr, size_t num, size_t topk, uint32_t* values,
          size_t* indices, bool largest = true, RunMode mode = RunMode::Naive);

void topk(const float* in_ptr, size_t num, size_t topk, float* values,
          size_t* indices, bool largest = true, RunMode mode = RunMode::Naive);

// special helpful top1
pair<int, int8_t> top1(const int8_t* in_ptr, size_t num, bool largest = true);

pair<int, uint8_t> top1(const uint8_t* in_ptr, size_t num, bool largest = true);

pair<int, int16_t> top1(const int16_t* in_ptr, size_t num, bool largest = true);

pair<int, uint16_t> top1(const uint16_t* in_ptr, size_t num,
                         bool largest = true);

pair<int, int32_t> top1(const int32_t* in_ptr, size_t num, bool largest = true);

pair<int, uint32_t> top1(const uint32_t* in_ptr, size_t num,
                         bool largest = true);

pair<int, float> top1(const float* in_ptr, size_t num, bool largest = true);

// special helpful top5
array<pair<int, int8_t>, 5> top5(const int8_t* in_ptr, size_t num,
                                 bool largest = true);

array<pair<int, uint8_t>, 5> top5(const uint8_t* in_ptr, size_t num,
                                  bool largest = true);

array<pair<int, int16_t>, 5> top5(const int16_t* in_ptr, size_t num,
                                  bool largest = true);

array<pair<int, uint16_t>, 5> top5(const uint16_t* in_ptr, size_t num,
                                   bool largest = true);

array<pair<int, int32_t>, 5> top5(const int32_t* in_ptr, size_t num,
                                  bool largest = true);

array<pair<int, uint32_t>, 5> top5(const uint32_t* in_ptr, size_t num,
                                   bool largest = true);

array<pair<int, float>, 5> top5(const float* in_ptr, size_t num,
                                bool largest = true);
}  // namespace cps
