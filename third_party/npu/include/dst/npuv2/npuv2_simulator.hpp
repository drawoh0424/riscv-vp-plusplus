#pragma once

#include "dst/npu_simulator.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class Npuv2Simulator : public NpuSimulator {
 public:
  static int getSramSize();

 public:
  Npuv2Simulator(const void *inst_bin, int inst_bin_size,
                 const void *weight = nullptr, int64_t weight_size = 0,
                 const SimSpace &ss = SimSpace());
  Npuv2Simulator(const char *inst_asm, int inst_asm_size = 0,
                 const void *weight = nullptr, int64_t weight_size = 0,
                 const SimSpace &ss = SimSpace());
  ~Npuv2Simulator() = default;

  void touchIoDdr(int io_ddr_size);
  void setWeight(const void *data, int64_t size, int64_t ddr_addr) override;

 protected:
  void touchSram();
  void createInstRunnerWithInstData() override;
};  // class Npuv2Simulator

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
