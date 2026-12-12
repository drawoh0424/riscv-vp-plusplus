#pragma once

#include "std.hpp"

namespace cps {

class Shape {
 public:
  using dim_t = int;
  using cod_t = int64_t;
  using addr_t = int64_t;
  using coord_t = vector<addr_t>;

 public:
  Shape();
  ~Shape();

  template <typename T>
  Shape(const vector<T> &v) {
    static_assert(std::is_integral<T>::value, "need integral data type");
    vector<dim_t> tmp;
    std::transform(v.begin(), v.end(), std::back_inserter(tmp),
                   [](T e) { return static_cast<dim_t>(e); });
    update(tmp);
  }
  template <typename T>
  Shape(const std::initializer_list<T> &l) {
    static_assert(std::is_integral<T>::value, "need integral data type");
    vector<dim_t> tmp;
    std::transform(l.begin(), l.end(), std::back_inserter(tmp),
                   [](T e) { return static_cast<dim_t>(e); });
    update(tmp);
  }

  template <typename T, typename... Ts>
  Shape(const T &first, const Ts &...args) {
    vector<dim_t> v;
    unpack(v, first, args...);
    update(v);
  }
  template <typename T>
  Shape(const T *dims, int ndim) {
    static_assert(std::is_integral<T>::value, "need integral data type");
    vector<dim_t> tmp;
    std::transform(dims, dims + ndim, std::back_inserter(tmp),
                   [](T e) { return static_cast<dim_t>(e); });
    update(tmp);
  }

 public:
  dim_t getDimNum() const { return dim_.size(); }
  vector<dim_t> getAllDim() const { return dim_; }

  dim_t dim() const { return dim_.size(); }
  dim_t dim(int idx) const { return operator[](idx); }
  size_t size() const { return ele_num_; }
  size_t size(int idx) const { return dim_.at(idx) * cod_.at(idx); }
  cod_t cod(int idx) const { return cod_[idx]; }
  dim_t operator[](int idx) const { return dim_.at(idx); }

  dim_t front() const { return operator[](0); }
  dim_t back() const { return operator[](getDimNum() - 1); }
  bool empty() const { return size() == 0; }

  void setDim(int idx, dim_t dim);
  void insertDim(int idx, dim_t dim);
  void eraseDim(int idx);

  addr_t coord2Addr(const coord_t &coord) const;
  coord_t addr2Coord(addr_t addr) const;

  int mulDim(int start_index = 0, int end_index = -1) const;

  bool operator==(const Shape &other) const;
  bool operator!=(const Shape &other) const;

  string getDimStr() const;
  string getCodStr() const;

 private:
  void update();
  void update(const vector<dim_t> &v);

  void unpack(vector<dim_t> &v) { return; }
  template <typename T>
  void unpack(vector<dim_t> &v, const T &t) {
    static_assert(std::is_integral<T>::value, "need integral data type");
    v.push_back(static_cast<dim_t>(t));
  }
  template <typename First, typename... Rest>
  void unpack(vector<dim_t> &v, const First &first, const Rest &...rest) {
    static_assert(std::is_integral<First>::value, "need integral data type");
    v.push_back(static_cast<dim_t>(first));
    unpack(v, rest...);  // recursive call using pack expansion syntax
  }

 private:
  size_t ele_num_{0};
  vector<dim_t> dim_;
  vector<cod_t> cod_;  // coefficient of dimension
};

ostream &operator<<(ostream &os, const Shape &shape);

// NOTE:
// for higher efficiency, user must guarantee following usage:
// 1. in addAddr, n must be equal or greater than 0
// 2. in subAddr, n must be equal or greater than 0
// 3. return value means n is so big, add/sub failed
int addAddr(const int *dim, int *coord, int ndim, int n);
int subAddr(const int *dim, int *coord, int ndim, int n);

int64_t mulDim(const int *dims, int ndim);
int64_t mulDim(const int64_t *dims, int ndim);
int64_t mulDim(const size_t *dims, int ndim);

}  // namespace cps
