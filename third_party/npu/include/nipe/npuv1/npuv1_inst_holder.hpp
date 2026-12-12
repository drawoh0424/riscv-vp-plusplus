#pragma once
// clang-format off

#include "nipe/inst_holder.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {


class Npuv1InstHolder final : public InstHolder {
public:
  static unique_ptr<Npuv1InstHolder> create(const string &name="");

public:
  explicit Npuv1InstHolder(const string &name="");
  ~Npuv1InstHolder() = default;

}; // class Npuv1InstHolder

} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
