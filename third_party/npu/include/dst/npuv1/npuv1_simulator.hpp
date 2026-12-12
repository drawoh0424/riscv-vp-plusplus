#pragma once

#include "dst/npu_simulator.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class Npuv1Simulator : public NpuSimulator {
 public:
  static int getSramSize();

 public:
  Npuv1Simulator(const void *inst_bin, int inst_bin_size,
                 const void *weight = nullptr, int64_t weight_size = 0,
                 const SimSpace &ss = SimSpace());
  Npuv1Simulator(const char *inst_asm, int inst_asm_size = 0,
                 const void *weight = nullptr, int64_t weight_size = 0,
                 const SimSpace &ss = SimSpace());
  virtual ~Npuv1Simulator() = default;

  void touchIoDdr(int io_ddr_size);

 protected:
  void touchSram();
  void createInstRunnerWithInstData() override;
};  // class Npuv1Simulator

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
