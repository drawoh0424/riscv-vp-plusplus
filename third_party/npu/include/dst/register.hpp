#pragma once

#include "dst/basis.hpp"

namespace cps {
namespace dst {

class Register {
 public:
  Register(int id, int number, int width);

  int id() const { return id_; }
  int number() const { return number_; }
  int width() const { return width_; }

  uint32_t read(int index) const;
  void read(vector<uint8_t>& vec, int index) const;
  void read(vector<int8_t>& vec, int index) const;
  void read(vector<uint16_t>& vec, int index) const;
  void read(vector<int16_t>& vec, int index) const;
  void read(vector<uint32_t>& vec, int index) const;
  void read(vector<int32_t>& vec, int index) const;
  void write(int index, uint32_t val);
  template <typename T>
  void write(int index, vector<T> vec);
  void fill(int line_index, int size, uint8_t value);

 protected:
 public:
  Register(const Register&) = delete;
  Register& operator=(const Register&) = delete;

 protected:
  int id_;
  int number_;
  int width_;
  std::vector<vector<uint8_t>> data_;
  mutable std::mutex mtx_;
};  // class Register

}  // namespace dst
}  // namespace cps
