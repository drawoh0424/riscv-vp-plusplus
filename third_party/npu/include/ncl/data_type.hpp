

#pragma once

#include "std.hpp"

namespace cps {

class DataType {
 public:
  // clang-format off
  // NOTE: TypeCode is the same as ONNX definition
  enum TypeCode {
    UNDEFINED = 0,
    // Basic types.
    FLOAT = 1,   // float
    UINT8 = 2,   // uint8_t
    INT8 = 3,    // int8_t
    UINT16 = 4,  // uint16_t
    INT16 = 5,   // int16_t
    INT32 = 6,   // int32_t
    INT64 = 7,   // int64_t
    STRING = 8,  // string
    BOOL = 9,    // bool

    // IEEE754 half-precision floating-point format (16 bits wide).
    // This format has 1 sign bit, 5 exponent bits, and 10 mantissa bits.
    FLOAT16 = 10,

    DOUBLE = 11,
    UINT32 = 12,
    UINT64 = 13,
    COMPLEX64 = 14,     // complex with float32 real and imaginary components
    COMPLEX128 = 15,    // complex with float64 real and imaginary components

    // Non-IEEE floating-point format based on IEEE754 single-precision
    // floating-point number truncated to 16 bits.
    // This format has 1 sign bit, 8 exponent bits, and 7 mantissa bits.
    BFLOAT16 = 16,
  };
  // clang-format on
  const static map<TypeCode, string> typeCodeName;
  const static map<TypeCode, int> typeCodeByte;

 public:
  DataType() = default;
  DataType(TypeCode code) : code_(code) {}
  DataType(int type) : code_(static_cast<TypeCode>(type)) {}
  ~DataType() = default;

  TypeCode code() const { return code_; }
  int type() const { return static_cast<int>(code_); }
  int byte() const { return typeCodeByte.at(code_); }
  string name() const { return typeCodeName.at(code_); }

  bool isSignedInt() const;
  bool isUnsignedInt() const;
  bool isInt() const;
  bool isFloat() const;

  bool operator==(const DataType& other) const {
    if (other.code_ != code_) return false;
    return true;
  }
  bool operator!=(const DataType& other) const { return !operator==(other); }

 private:
  TypeCode code_;
};

}  // namespace cps
