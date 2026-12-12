#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class SyncInstRunner final : public Npuv2InstRunner {
 public:
  SyncInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~SyncInstRunner() = default;

  static unique_ptr<SyncInstRunner> create(BankManager *bm,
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
  uint64_t ext_wait_;
  uint64_t hsk_set_;
  uint64_t irq_code_;
};  // class SyncInstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
