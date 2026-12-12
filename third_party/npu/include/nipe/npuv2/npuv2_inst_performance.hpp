#pragma once
// clang-format off

#include "nipe/inst_performance.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class Npuv2InstPerformance final : public InstPerformance {
 public:
  static Npuv2InstPerformance *getInstance();

 public:
  ~Npuv2InstPerformance() = default;

 private:
   Npuv2InstPerformance();
}; // class Npuv2InstPerformance

} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
