#pragma once

#include "nipe/inst_performance.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class Npuv1InstPerformance final : public InstPerformance {
 public:
  static Npuv1InstPerformance *getInstance();

 public:
  ~Npuv1InstPerformance() = default;

 private:
  Npuv1InstPerformance();
};  // class Npuv1InstPerformance

}  // namespace npuv1
}  // namespace nipe
}  // namespace cps
