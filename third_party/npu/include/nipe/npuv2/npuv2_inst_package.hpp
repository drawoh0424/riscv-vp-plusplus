#pragma once
// clang-format off

#include "nipe/inst_package.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class Npuv2InstPackage final : public InstPackage {

public:
  explicit Npuv2InstPackage(const string &name="");
  ~Npuv2InstPackage() = default;
public:
  static unique_ptr<Npuv2InstPackage> create(const string &name="");
}; // class Npuv2InstPackage

} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
