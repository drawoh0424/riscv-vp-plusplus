#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class FinishInstRunner final : public Npuv2InstRunner {
 public:
  FinishInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~FinishInstRunner() = default;

  static unique_ptr<FinishInstRunner> create(BankManager *bm,
                                             const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

 private:
  uint64_t opcode_;
  uint64_t optype_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t funct_;
};  // class FinishInstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
