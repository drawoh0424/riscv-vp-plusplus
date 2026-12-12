#pragma once
// clang-format off

#include "nipe/inst_holder.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class Npuv2InstHolder final : public InstHolder {
public:
  static unique_ptr<Npuv2InstHolder> create(const string &name="");

public:
  explicit Npuv2InstHolder(const string &name="");
  ~Npuv2InstHolder() = default;

}; // class Npuv2InstHolder

} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
