
#pragma once

#include "data_type.hpp"
#include "shape.hpp"

namespace cps {

// support two ways to create Tensor object:
// 1. allocate buffer inside Tensor object
// 2. allocate buffer outside Tensor object
class Tensor {
 public:
  Tensor() = default;
  Tensor(const Tensor &);
  Tensor &operator=(const Tensor &);
  Tensor(Tensor &&);
  Tensor &operator=(Tensor &&);

  Tensor(const Shape &shape, const DataType &dtype);
  Tensor(void *buf, const Shape &shape, const DataType &dtype);
  ~Tensor();

  Tensor clone() const;

  void reshape(const Shape &shape);
  void as(const Shape &shape, const DataType &dtype);

  int dim() const { return shape_.dim(); }
  int dim(int idx) const { return shape_.dim(idx); }
  int cod(int idx) const { return shape_.cod(idx); }
  int64_t size() const { return shape_.size(); }
  int64_t byte() const { return shape_.size() * dtype_.byte(); }

  bool isSignedInt() const { return dtype_.isSignedInt(); }
  bool isUnsignedInt() const { return dtype_.isUnsignedInt(); }
  bool isInt() const { return dtype_.isInt(); }
  bool isFloat() const { return dtype_.isFloat(); }

  const void *data() const { return buf_; }
  void *data() { return buf_; }

  const Shape &shape() const { return shape_; }
  const DataType &dtype() const { return dtype_; }

  bool empty() const { return buf_ == nullptr; }

  template <typename T>
  void fill(T val) {
    NCL_CHECK(std::is_arithmetic<T>::value);
    NCL_CHECK(sizeof(T) == dtype().byte());
    auto *ptr = (T *)buf_;
    std::fill(ptr, ptr + size(), val);
  }

 private:
  void release();

 private:
  void *buf_;
  Shape shape_;
  DataType dtype_;
  std::atomic<int> *refcount_{nullptr};
};

}  // namespace cps
