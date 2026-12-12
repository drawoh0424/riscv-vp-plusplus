#pragma once
// clang-format off

#include "nipe/inst_factory.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class Npuv2InstFactory final : public InstFactory {
public:
  ~Npuv2InstFactory() = default;

public:
  static Npuv2InstFactory *getInstance();

protected:
  Npuv2InstFactory();

}; // class Npuv2InstFactory


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
