
#pragma once
// clang-format off

#include "nipe/inst_package.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class Npuv1InstPackage final : public InstPackage {

public:
  explicit Npuv1InstPackage(const string &name="");
  ~Npuv1InstPackage() = default;
public:
  static unique_ptr<Npuv1InstPackage> create(const string &name="");
}; // class Npuv1InstPackage

} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
