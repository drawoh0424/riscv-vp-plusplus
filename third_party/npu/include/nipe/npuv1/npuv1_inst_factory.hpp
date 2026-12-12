#pragma once
// clang-format off

#include "nipe/inst_factory.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class Npuv1InstFactory final : public InstFactory {
public:
  ~Npuv1InstFactory() = default;

public:
  static Npuv1InstFactory *getInstance();

protected:
  Npuv1InstFactory();

}; // class Npuv1InstFactory


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
